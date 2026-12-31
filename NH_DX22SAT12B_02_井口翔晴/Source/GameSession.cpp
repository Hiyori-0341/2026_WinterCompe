#include "GameSession.h"
#include "RunResult.h"
#include "RunState.h"

#include <algorithm>
#include <array>
#include <limits>

namespace
{
    bool TransferItem(
        Inventory& source,
        Inventory& destination,
        const InventoryItem& item,
        int count)
    {
        if (count <= 0)
        {
            return false;
        }

        // コピー上で操作し、両方成功してから反映する
        Inventory nextSource = source;
        Inventory nextDestination = destination;

        if (const auto* material =
            std::get_if<MaterialID>(&item))
        {
            if (!nextSource.RemoveMaterial(
                *material, count))
            {
                return false;
            }

            if (!nextDestination.AddMaterial(
                *material, count))
            {
                return false;
            }
        }
        else if (const auto* consumable =
            std::get_if<ConsumableID>(&item))
        {
            const auto* data =
                FindConsumableData(*consumable);

            if (!data || data->expiresAfterRun)
            {
                return false;
            }

            if (!nextSource.RemoveConsumable(
                *consumable, count))
            {
                return false;
            }

            if (!nextDestination.AddConsumable(
                *consumable, count))
            {
                return false;
            }
        }
        else
        {
            // 武器は倉庫の対象外
            return false;
        }

        source = nextSource;
        destination = nextDestination;

        return true;
    }
}

void GameSession::Reset()
{
    m_selectedBuild = BuildID::Standard;
    m_townInventory.Clear();
    m_warehouse.Clear();
    m_questBook.Clear();
    m_nextQuestID = 1;

    m_questRandom.seed(std::random_device{}());

    // 難易度ごとに2件ずつ、最大6件生成する
    RefillQuestSlots();

    m_runInProgress = false;
    m_money = 0;
}

BuildID GameSession::GetSelectedBuild() const
{
    return m_selectedBuild;
}

bool GameSession::SelectBuild(BuildID id)
{
    if (!FindBuildData(id))
    {
        return false;
    }

    m_selectedBuild = id;

    return true;
}

void GameSession::ApplyRunResult(
    const RunResult& result)
{
    if (!m_runInProgress)
    {
        return;
    }

    m_runInProgress = false;

    if (result.end == RunEnd::Returned ||
        result.end == RunEnd::Cleared)
    {
        m_townInventory = result.carried;

        // 地上には探索限定品を保持しない
        m_townInventory.RemoveExpiredAfterRun();
    }
    else
    {
        // 死亡時は探索中の持ち物を失う
        m_townInventory.Clear();
    }

    // 先に、今回の探索による進捗を反映する
    m_questBook.ApplyRunRecord(
        result.quests,
        m_townInventory);

    // 探索終了時に、未受注の更新と報告済みの整理・補充を行う
    RefreshUnacceptedQuests();
    m_questBook.ArchiveReported();
    RefillQuestSlots();
}

const Inventory&
GameSession::GetTownInventory() const
{
    return m_townInventory;
}

bool GameSession::BeginRun()
{
    if (m_runInProgress)
    {
        return false;
    }

    // 持ち込み内容は開始設定へコピー済み
    m_townInventory.Clear();

    m_runInProgress = true;
    return true;
}

const Inventory&
GameSession::GetWarehouse() const
{
    return m_warehouse;
}

bool GameSession::DepositItem(
    const InventoryItem& item,
    int count)
{
    if (m_runInProgress)
    {
        return false;
    }

    const bool moved = TransferItem(
        m_townInventory,
        m_warehouse,
        item,
        count);

    if (moved)
    {
        m_questBook.RefreshDeliveries(
            m_townInventory);
    }

    return moved;
}

bool GameSession::WithdrawItem(
    const InventoryItem& item,
    int count)
{
    if (m_runInProgress)
    {
        return false;
    }

    const bool moved = TransferItem(
        m_warehouse,
        m_townInventory,
        item,
        count);

    if (moved)
    {
        m_questBook.RefreshDeliveries(
            m_townInventory);
    }

    return moved;
}

std::int64_t GameSession::GetMoney() const
{
    return m_money;
}

const QuestBook& GameSession::GetQuestBook() const
{
    return m_questBook;
}

bool GameSession::AcceptQuest(QuestInstanceID id)
{
    if (m_runInProgress)
    {
        return false;
    }

    return m_questBook.Accept(
        id,
        m_townInventory);
}

QuestReportResult GameSession::ReportQuest(
    QuestInstanceID id)
{
    if (m_runInProgress)
    {
        return QuestReportResult::Busy;
    }

    return m_questBook.Report(
        id,
        m_townInventory,
        m_warehouse,
        m_money);
}

void GameSession::RefreshUnacceptedQuests()
{
    // 差し替える前の一覧をコピーする
    const auto quests = m_questBook.GetQuests();

    for (const auto& quest : quests)
    {
        if (quest.state != QuestState::NotAccepted)
        {
            continue;
        }

        // 難易度は維持し、目標と報酬を再抽選する
        auto replacement = GenerateQuest(
            m_nextQuestID,
            quest.difficulty,
            RunState::MAX_FLOOR,
            m_questRandom);

        if (!replacement)
        {
            continue;
        }

        if (m_questBook.ReplaceUnaccepted(
            quest.id,
            *replacement))
        {
            ++m_nextQuestID;
        }
    }
}

void GameSession::RefillQuestSlots()
{
    constexpr int QUESTS_PER_DIFFICULTY = 2;
    std::array<int, 3> counts{};

    for (const auto& quest : m_questBook.GetQuests())
    {
        const auto index = static_cast<std::size_t>(quest.difficulty);
        if (index < counts.size()) ++counts[index];
    }

    for (std::size_t i = 0; i < counts.size(); ++i)
    {
        while (counts[i] < QUESTS_PER_DIFFICULTY)
        {
            auto quest = GenerateQuest(
                m_nextQuestID,
                static_cast<QuestDifficulty>(i),
                RunState::MAX_FLOOR,
                m_questRandom);

            if (!quest || !m_questBook.Add(*quest)) break;

            ++m_nextQuestID;
            ++counts[i];
        }
    }
}
