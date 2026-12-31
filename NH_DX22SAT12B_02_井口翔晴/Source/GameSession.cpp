#include "GameSession.h"
#include "RunResult.h"

#include <algorithm>

void GameSession::Reset()
{
    m_selectedBuild = BuildID::Standard;
    m_quest = {};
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