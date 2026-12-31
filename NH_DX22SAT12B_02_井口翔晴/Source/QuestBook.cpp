#include "QuestBook.h"
#include <algorithm>
#include <limits>
#include <utility>
namespace
{
    int Owned(const Inventory& bag, const DeliveryItem& item)
    {
        if (const auto* id = std::get_if<MaterialID>(&item)) return bag.GetMaterialCount(*id);
        return bag.GetConsumableCount(std::get<ConsumableID>(item));
    }
}
void QuestBook::Clear()
{
    m_quests.clear();
    m_history.clear();
}
const std::vector<QuestInstance>& QuestBook::GetQuests()const { return m_quests; }
const QuestInstance* QuestBook::Find(QuestInstanceID id)const
{
    for (const auto& q : m_quests)if (q.id == id)return &q; return nullptr;
}
QuestInstance* QuestBook::FindMutable(QuestInstanceID id)
{
    for (auto& q : m_quests)if (q.id == id)return &q; return nullptr;
}
bool QuestBook::Add(QuestInstance quest)
{
    if (quest.id == 0 || HasQuestID(quest.id) || GetQuestTarget(quest) <= 0)return false;
    quest.state = QuestState::NotAccepted; quest.progress = 0;
    m_quests.push_back(std::move(quest)); return true;
}
bool QuestBook::Accept(QuestInstanceID id, const Inventory& bag)
{
    auto* q = FindMutable(id);
    if (!q || q->state != QuestState::NotAccepted)return false;
    int active = 0; for (const auto& entry : m_quests)
        if (entry.state == QuestState::Accepted || entry.state == QuestState::Completed)++active;
    if (active >= MAX_ACTIVE_QUESTS)return false;
    q->state = QuestState::Accepted; q->progress = 0; RefreshDeliveries(bag); return true;
}
std::vector<QuestInstanceID> QuestBook::GetActiveQuestIDs()const
{
    std::vector<QuestInstanceID> ids; for (const auto& q : m_quests)
        if (q.state == QuestState::Accepted || q.state == QuestState::Completed)ids.push_back(q.id);
    return ids;
}
void QuestBook::RefreshDeliveries(const Inventory& bag)
{
    for (auto& q : m_quests)
    {
        const auto* objective = std::get_if<DeliverObjective>(&q.objective);
        if (!objective || (q.state != QuestState::Accepted && q.state != QuestState::Completed))continue;
        q.progress = std::clamp(Owned(bag, objective->item), 0, objective->count);
        q.state = q.progress >= objective->count ? QuestState::Completed : QuestState::Accepted;
    }
}
void QuestBook::ApplyRunRecord(const QuestRunRecord& record, const Inventory& bag)
{
    for (const auto id : record.questIDs)
    {
        auto* q = FindMutable(id); if (!q || q->state != QuestState::Accepted)continue;
        if (std::holds_alternative<DeliverObjective>(q->objective))continue;
        if (!record.survived) { q->progress = 0; continue; }
        if (const auto* p = std::get_if<DefeatObjective>(&q->objective))
        {
            const auto index = static_cast<std::size_t>(p->enemy);
            if (index >= record.kills.size())continue;
            q->progress = std::clamp(record.kills[index], 0, p->count);
        }
        else if (const auto* p = std::get_if<ReachFloorObjective>(&q->objective))
            q->progress = std::clamp(record.reachedFloor, 0, p->floor);
        if (q->progress >= GetQuestTarget(*q))q->state = QuestState::Completed;
    }
    RefreshDeliveries(bag);
}
QuestReportResult QuestBook::Report(QuestInstanceID id, Inventory& bag,
    Inventory& warehouse, std::int64_t& money)
{
    RefreshDeliveries(bag);
    auto* q = FindMutable(id);
    if (!q || q->state != QuestState::Completed)return QuestReportResult::NotCompleted;
    const auto& reward = q->reward;
    if (reward.money < 0 || money < 0)return QuestReportResult::InvalidReward;
    if (money > (std::numeric_limits<std::int64_t>::max)() - reward.money)
        return QuestReportResult::MoneyLimit;
    Inventory nextBag = bag, nextWarehouse = warehouse;
    if (const auto* objective = std::get_if<DeliverObjective>(&q->objective))
    {
        bool removed = false;
        if (const auto* item = std::get_if<MaterialID>(&objective->item))
            removed = nextBag.RemoveMaterial(*item, objective->count);
        else
        {
            const auto consumable = std::get<ConsumableID>(objective->item);
            const auto* data = FindConsumableData(consumable);
            if (!data || data->expiresAfterRun)return QuestReportResult::InvalidReward;
            removed = nextBag.RemoveConsumable(consumable, objective->count);
        }
        if (!removed)return QuestReportResult::NotCompleted;
    }
    for (const auto& item : reward.materials)
    {
        if (item.count <= 0 || static_cast<std::size_t>(item.id) >= static_cast<std::size_t>(MaterialID::Count))
            return QuestReportResult::InvalidReward;
        if (!nextWarehouse.AddMaterial(item.id, item.count))return QuestReportResult::WarehouseFull;
    }
    bag = nextBag; warehouse = nextWarehouse; money += reward.money; q->state = QuestState::Reported;
    RefreshDeliveries(bag); return QuestReportResult::Success;
}
bool QuestBook::ReplaceUnaccepted(
    QuestInstanceID oldID,
    QuestInstance replacement)
{
    auto* current = FindMutable(oldID);

    if (!current ||
        current->state != QuestState::NotAccepted)
    {
        return false;
    }

    // 新しいクエストには、未使用のIDを付ける
    if (replacement.id == 0 ||
        HasQuestID(replacement.id) ||
        GetQuestTarget(replacement) <= 0)
    {
        return false;
    }

    replacement.state = QuestState::NotAccepted;
    replacement.progress = 0;

    *current = std::move(replacement);
    return true;
}

const std::vector<QuestInstance>& QuestBook::GetHistory() const
{
    return m_history;
}

bool QuestBook::HasQuestID(QuestInstanceID id) const
{
    if (Find(id)) return true;
    return std::any_of(m_history.begin(), m_history.end(),
        [id](const QuestInstance& quest) { return quest.id == id; });
}

void QuestBook::ArchiveReported()
{
    auto it = m_quests.begin();
    while (it != m_quests.end())
    {
        if (it->state != QuestState::Reported)
        {
            ++it;
            continue;
        }
        m_history.push_back(*it);
        it = m_quests.erase(it);
    }
}
