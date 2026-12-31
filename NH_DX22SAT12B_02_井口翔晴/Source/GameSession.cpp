#include "GameSession.h"
#include "RunResult.h"

#include <algorithm>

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
    m_quest = {};
    m_townInventory.Clear();
    m_warehouse.Clear();
    m_runInProgress = false;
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

bool GameSession::AcceptQuest(QuestID id)
{
    if (!FindQuestData(id))
    {
        return false;
    }

    // 今回は同時受注1件、完了後の再受注なし
    if (m_quest.state != QuestState::NotAccepted)
    {
        return false;
    }

    m_quest.id = id;
    m_quest.state = QuestState::Accepted;
    m_quest.progress = 0;

    return true;
}

const QuestProgress&
GameSession::GetQuestProgress() const
{
    return m_quest;
}

std::optional<QuestID>
GameSession::GetActiveQuestID() const
{
    if (m_quest.state != QuestState::Accepted)
    {
        return std::nullopt;
    }

    return m_quest.id;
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

    // ここに持ち物反映処理を追加

    if (m_quest.state != QuestState::Accepted)
    {
        return;
    }

    // 出発時に受注していたクエストだけを対象にする
    if (!result.quest ||
        *result.quest != m_quest.id)
    {
        return;
    }

    const auto* data =
        FindQuestData(m_quest.id);

    if (!data)
    {
        return;
    }

    if (result.end == RunEnd::Died)
    {
        m_quest.progress = 0;
        return;
    }

    // 1回の探索で達成する条件なので、加算しない
    m_quest.progress = std::clamp(
        result.normalEnemyKills,
        0,
        data->requiredKills);

    if (m_quest.progress >= data->requiredKills)
    {
        m_quest.state = QuestState::Completed;
    }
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

    return TransferItem(
        m_townInventory,
        m_warehouse,
        item,
        count);
}

bool GameSession::WithdrawItem(
    const InventoryItem& item,
    int count)
{
    if (m_runInProgress)
    {
        return false;
    }

    return TransferItem(
        m_warehouse,
        m_townInventory,
        item,
        count);
}