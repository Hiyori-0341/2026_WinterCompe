#include "GameSession.h"
#include "RunResult.h"
#include "RunState.h"

#include <algorithm>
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
    for (int i = 0; i < 6; ++i)
    {
        const auto difficulty =
            static_cast<QuestDifficulty>(i % 3);

        auto quest = GenerateQuest(
            m_nextQuestID++,
            difficulty,
            RunState::MAX_FLOOR,
            m_questRandom);

        if (quest)
        {
            m_questBook.Add(*quest);
        }
    }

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

	// クエストの進行状況を更新する
    m_questBook.ApplyRunRecord(
        result.quests,
        m_townInventory);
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