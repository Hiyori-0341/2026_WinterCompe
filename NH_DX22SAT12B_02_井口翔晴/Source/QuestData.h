#pragma once

enum class QuestID
{
    NormalEnemyHunt,
    Count,
};

enum class QuestState
{
    NotAccepted,
    Accepted,
    Completed,
};

struct QuestData
{
    const char* name;
    const char* description;
    int requiredKills;
};

struct QuestProgress
{
    QuestID id = QuestID::NormalEnemyHunt;
    QuestState state = QuestState::NotAccepted;

    // íºãﬂÇÃê∂ä“ÇµÇΩíTçıÇ≈ÇÃêiíª
    int progress = 0;
};

const QuestData* FindQuestData(QuestID id);