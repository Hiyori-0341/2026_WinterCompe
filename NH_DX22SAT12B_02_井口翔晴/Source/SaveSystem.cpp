#include "SaveSystem.h"
#include "GameSession.h"
#include "RunState.h"
#include "json.hpp"
#include <Windows.h>
#include <fstream>
#include <sstream>
#include <set>
#include <limits>
#include <stdexcept>

namespace
{
    using Json = nlohmann::json;
    void Require(bool condition) { if (!condition) throw std::runtime_error("Invalid save data."); }
    std::int64_t Number(const Json& j, std::int64_t low, std::int64_t high)
    {
        Require(j.is_number_integer());
        if (j.is_number_unsigned()) Require(j.get<std::uint64_t>() <= static_cast<std::uint64_t>(high));
        const auto value = j.get<std::int64_t>();
        Require(value >= low && value <= high);
        return value;
    }
    QuestInstanceID ID(const Json& j)
    {
        Require(j.is_number_integer());
        if (!j.is_number_unsigned()) Require(j.get<std::int64_t>() > 0);
        const auto id = j.get<QuestInstanceID>();
        Require(id > 0 && id < (std::numeric_limits<QuestInstanceID>::max)());
        return id;
    }
    Json WriteInventory(const Inventory& inventory)
    {
        Json j; j["materials"] = Json::array(); j["consumables"] = Json::array();
        for (int i = 0; i < static_cast<int>(MaterialID::Count); ++i)
            j["materials"].push_back(inventory.GetMaterialCount(static_cast<MaterialID>(i)));
        for (int i = 0; i < static_cast<int>(ConsumableID::Count); ++i)
            j["consumables"].push_back(inventory.GetConsumableCount(static_cast<ConsumableID>(i)));
        return j;
    }
    Inventory ReadInventory(const Json& j, int capacity)
    {
        Inventory inventory(capacity);
        const auto& materials = j.at("materials"); const auto& consumables = j.at("consumables");
        Require(materials.is_array() && materials.size() <= static_cast<std::size_t>(MaterialID::Count));
        Require(consumables.is_array() && consumables.size() <= static_cast<std::size_t>(ConsumableID::Count));
        for (std::size_t i = 0; i < materials.size(); ++i)
        {
            const int count = static_cast<int>(Number(materials[i], 0, capacity));
            if (count) Require(inventory.AddMaterial(static_cast<MaterialID>(i), count));
        }
        for (std::size_t i = 0; i < consumables.size(); ++i)
        {
            const int count = static_cast<int>(Number(consumables[i], 0, capacity));
            const auto id = static_cast<ConsumableID>(i);
            Require(!count || !FindConsumableData(id)->expiresAfterRun);
            if (count) Require(inventory.AddConsumable(id, count));
        }
        return inventory;
    }
    Json WriteQuest(const QuestInstance& q)
    {
        Json j = {{"id",q.id},{"difficulty",static_cast<int>(q.difficulty)},
            {"state",static_cast<int>(q.state)},{"progress",q.progress},
            {"rewardKind",static_cast<int>(q.rewardKind)},{"money",q.reward.money}};
        Json goal;
        if (const auto* p = std::get_if<DefeatObjective>(&q.objective))
            goal = {{"type","defeat"},{"enemy",static_cast<int>(p->enemy)},{"count",p->count}};
        else if (const auto* p = std::get_if<DeliverObjective>(&q.objective))
        {
            goal = {{"type","deliver"},{"count",p->count},{"material",std::holds_alternative<MaterialID>(p->item)}};
            goal["item"] = std::holds_alternative<MaterialID>(p->item)
                ? static_cast<int>(std::get<MaterialID>(p->item)) : static_cast<int>(std::get<ConsumableID>(p->item));
        }
        else goal = {{"type","reach"},{"floor",std::get<ReachFloorObjective>(q.objective).floor}};
        j["goal"] = goal; j["materials"] = Json::array();
        for (const auto& r : q.reward.materials) j["materials"].push_back({{"id",static_cast<int>(r.id)},{"count",r.count}});
        return j;
    }
    QuestInstance ReadQuest(const Json& j)
    {
        QuestInstance q; q.id = ID(j.at("id"));
        q.difficulty = static_cast<QuestDifficulty>(Number(j.at("difficulty"),0,2));
        q.state = static_cast<QuestState>(Number(j.at("state"),0,3));
        q.rewardKind = static_cast<QuestRewardKind>(Number(j.at("rewardKind"),0,2));
        q.reward.money = Number(j.at("money"),0,(std::numeric_limits<std::int64_t>::max)());
        const auto& goal = j.at("goal"); const auto type = goal.at("type").get<std::string>();
        if (type == "defeat") q.objective = DefeatObjective{
            static_cast<EnemyType>(Number(goal.at("enemy"),0,static_cast<int>(EnemyType::Count)-1)),
            static_cast<int>(Number(goal.at("count"),1,1000000))};
        else if (type == "deliver")
        {
            DeliveryItem item;
            if (goal.at("material").get<bool>()) item = static_cast<MaterialID>(Number(goal.at("item"),0,static_cast<int>(MaterialID::Count)-1));
            else
            {
                const auto id = static_cast<ConsumableID>(Number(goal.at("item"),0,static_cast<int>(ConsumableID::Count)-1));
                Require(!FindConsumableData(id)->expiresAfterRun); item = id;
            }
            q.objective = DeliverObjective{item,static_cast<int>(Number(goal.at("count"),1,1000000))};
        }
        else { Require(type == "reach"); q.objective = ReachFloorObjective{static_cast<int>(Number(goal.at("floor"),1,RunState::MAX_FLOOR))}; }
        q.progress = static_cast<int>(Number(j.at("progress"),0,GetQuestTarget(q)));
        Require(q.state != QuestState::NotAccepted || q.progress == 0);
        Require((q.state != QuestState::Completed && q.state != QuestState::Reported) || q.progress == GetQuestTarget(q));
        const auto& rewards = j.at("materials"); Require(rewards.is_array() && rewards.size() <= 100);
        for (const auto& r : rewards) q.reward.materials.push_back({
            static_cast<MaterialID>(Number(r.at("id"),0,static_cast<int>(MaterialID::Count)-1)),
            static_cast<int>(Number(r.at("count"),1,1000000))});
        return q;
    }
}

std::filesystem::path SaveSystem::DefaultPath()
{
    wchar_t buffer[32768]{};
    const DWORD size = GetEnvironmentVariableW(L"LOCALAPPDATA",buffer,32768);
    if (size > 0 && size < 32768) return std::filesystem::path(buffer) / L"WinterCompe" / L"save.json";
    const DWORD length = GetModuleFileNameW(nullptr,buffer,32768);
    if (!length || length >= 32768) throw std::runtime_error("Save directory unavailable.");
    return std::filesystem::path(buffer).parent_path() / L"Save" / L"save.json";
}
bool SaveSystem::Exists(const std::filesystem::path& path)
{
    std::error_code ec; return std::filesystem::exists(path,ec);
}
bool SaveSystem::Save(const GameSession& s, std::string& error, const std::filesystem::path& path)
{
    error.clear();
    try
    {
        const auto content = Serialize(s); Require(content.size() <= 8 * 1024 * 1024);
        if (!path.parent_path().empty()) std::filesystem::create_directories(path.parent_path());
        auto temporary = path; temporary += L".tmp";
        { std::ofstream out(temporary,std::ios::binary|std::ios::trunc); out << content; out.flush(); Require(out.good()); out.close(); Require(!out.fail()); }
        if (!MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
            throw std::runtime_error("Cannot replace save file.");
        return true;
    }
    catch (const std::exception& e) { error = e.what(); return false; }
}
bool SaveSystem::Load(GameSession& s, std::string& error, const std::filesystem::path& path)
{
    error.clear();
    try
    {
        Require(!s.m_runInProgress && std::filesystem::file_size(path) <= 8 * 1024 * 1024);
        std::ifstream input(path,std::ios::binary); Require(input.good()); Json j; input >> j;
        input >> std::ws; Require(input.eof());
        return Deserialize(s, j.dump(), error);
    }
    catch (const std::exception& e) { error = e.what(); return false; }
}

std::string SaveSystem::Serialize(const GameSession& s)
{
        Require(!s.m_runInProgress);
        Json j = {{"version",1},{"money",s.m_money},{"selectedBuild",static_cast<int>(s.m_selectedBuild)},
            {"nextQuestID",s.m_nextQuestID},{"bag",WriteInventory(s.m_townInventory)},
            {"warehouse",WriteInventory(s.m_warehouse)},{"unlocked",s.m_unlockedBuilds}};
        std::ostringstream rng; rng << s.m_questRandom; j["random"] = rng.str();
        j["quests"] = Json::array(); j["history"] = Json::array();
        for (const auto& q : s.m_questBook.m_quests) j["quests"].push_back(WriteQuest(q));
        for (const auto& q : s.m_questBook.m_history) j["history"].push_back(WriteQuest(q));
        return j.dump(2);

}

bool SaveSystem::Deserialize(GameSession& s, const std::string& data, std::string& error)
{
    error.clear();
    try
    {
        Require(!s.m_runInProgress);
        const auto j = Json::parse(data);
        Require(Number(j.at("version"),1,1) == 1);
        GameSession next; next.Reset();
        next.m_money = Number(j.at("money"),0,(std::numeric_limits<std::int64_t>::max)());
        next.m_townInventory = ReadInventory(j.at("bag"),next.m_townInventory.GetCapacity());
        next.m_warehouse = ReadInventory(j.at("warehouse"),next.m_warehouse.GetCapacity());
        const auto& unlocked = j.at("unlocked"); Require(unlocked.is_array() && unlocked.size() <= next.m_unlockedBuilds.size());
        for (std::size_t i=0;i<unlocked.size();++i) { Require(unlocked[i].is_boolean()); next.m_unlockedBuilds[i] = unlocked[i].get<bool>(); }
        for (std::size_t i=0;i<next.m_unlockedBuilds.size();++i)
            Require(!FindBuildData(static_cast<BuildID>(i))->unlock.initiallyUnlocked || next.m_unlockedBuilds[i]);
        next.m_selectedBuild = static_cast<BuildID>(Number(j.at("selectedBuild"),0,static_cast<int>(BuildID::Count)-1));
        Require(next.IsBuildUnlocked(next.m_selectedBuild));
        next.m_questBook.Clear(); std::set<QuestInstanceID> ids; QuestInstanceID maxID = 0; int active = 0;
        for (const auto* name : {"quests","history"})
        {
            const auto& list = j.at(name); Require(list.is_array());
            for (const auto& entry : list)
            {
                auto q = ReadQuest(entry); Require(ids.insert(q.id).second); maxID = (std::max)(maxID,q.id);
                const bool history = std::string(name) == "history";
                Require(!history || q.state == QuestState::Reported);
                if (!history && (q.state == QuestState::Accepted || q.state == QuestState::Completed)) ++active;
                (history ? next.m_questBook.m_history : next.m_questBook.m_quests).push_back(std::move(q));
            }
        }
        Require(active <= 3); next.m_nextQuestID = ID(j.at("nextQuestID")); Require(next.m_nextQuestID > maxID);
        std::istringstream rng(j.at("random").get<std::string>()); Require(static_cast<bool>(rng >> next.m_questRandom));
        next.m_questBook.RefreshDeliveries(next.m_townInventory);
        s = std::move(next); return true;
    }
    catch (const std::exception& e) { error = e.what(); return false; }
}
