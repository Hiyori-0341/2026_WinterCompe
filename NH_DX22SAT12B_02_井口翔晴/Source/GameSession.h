#pragma once

#include "BuildData.h"
#include <optional>
#include "QuestData.h"

struct RunResult;

// ƒV[ƒ“‚ğØ‚è‘Ö‚¦‚Ä‚à•Û‚·‚éƒQ[ƒ€î•ñ
class GameSession
{
public:
    void Reset();

    BuildID GetSelectedBuild() const;

    bool SelectBuild(BuildID id);

    bool AcceptQuest(QuestID id);

    const QuestProgress& GetQuestProgress() const;

    std::optional<QuestID> GetActiveQuestID() const;

    void ApplyRunResult(const RunResult& result);

private:
    BuildID m_selectedBuild = BuildID::Standard;
	QuestProgress m_quest;
};