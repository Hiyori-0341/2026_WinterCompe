#pragma once
#include <cstdint>
#include <vector>

#include "Material.h"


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
    Reported,
};

enum class QuestReportResult
{
    Success,
    NotCompleted,
    WarehouseFull,
    InvalidReward,
    MoneyLimit,
    Busy,
};

struct MaterialReward
{
    MaterialID id;
    int count;
};

struct QuestReward
{
    std::int64_t money = 0;

    std::vector<MaterialReward> materials;
};

struct QuestData
{
    const char* name;
    const char* description;
    int requiredKills;

    QuestReward reward;
};

struct QuestProgress
{
    QuestID id = QuestID::NormalEnemyHunt;
    QuestState state = QuestState::NotAccepted;

    // íºãﬂÇÃê∂ä“ÇµÇΩíTçıÇ≈ÇÃêiíª
    int progress = 0;
};

const QuestData* FindQuestData(QuestID id);