#pragma once
#include <array>
#include <cstdint>
#include <optional>
#include <random>
#include <variant>
#include <vector>
#include "QuestData.h"
#include "EnemyData.h"
#include "ConsumableData.h"

using QuestInstanceID = std::uint64_t; // 0 is invalid; not an array index.

enum class QuestDifficulty 
{
    Easy,
    Normal,
    Hard
};

enum class QuestRewardKind 
{ 
    MoneyOnly,
    MaterialsOnly,
    Both
};

struct DefeatObjective 
{ 
    EnemyType enemy; 
    int count;
};

using DeliveryItem = std::variant<MaterialID, ConsumableID>;

struct DeliverObjective
{ 
    DeliveryItem item; 
    int count;
};

struct ReachFloorObjective
{ 
    int floor;
};

using QuestObjective = std::variant<DefeatObjective, DeliverObjective, ReachFloorObjective>;

struct QuestInstance
{
    QuestInstanceID id = 0;
    QuestDifficulty difficulty = QuestDifficulty::Easy;
    QuestObjective objective = ReachFloorObjective{ 1 };
    QuestRewardKind rewardKind = QuestRewardKind::MoneyOnly;
    QuestReward reward{};
    QuestState state = QuestState::NotAccepted;
    int progress = 0;
};

struct QuestRunRecord
{
    std::vector<QuestInstanceID> questIDs;
    std::array<int, static_cast<std::size_t>(EnemyType::Count)> kills{};
    int reachedFloor = 1;
    bool survived = false;
};

std::optional<QuestInstance> GenerateQuest(QuestInstanceID id,
    QuestDifficulty difficulty, int maxFloor, std::mt19937& random);
int GetQuestTarget(const QuestInstance& quest);