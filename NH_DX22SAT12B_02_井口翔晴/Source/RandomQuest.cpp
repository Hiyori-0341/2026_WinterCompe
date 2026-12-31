#include "RandomQuest.h"
#include <algorithm>
namespace
{
    struct Profile
    {
        int killMin, killMax, deliveryMin, deliveryMax, floorMin, floorMax;
        int moneyMin, moneyMax, materialMin, materialMax;
        double moneyWeight, materialWeight, bothWeight;
    };
    constexpr Profile PROFILES[] = {
        {2,4, 1,2, 1,2, 60,100, 1,2, 6,3,1},
        {5,7, 3,4, 3,4, 140,220, 3,5, 3,3,4},
        {8,10,5,6, 5,6, 280,400, 6,8, 2,2,6},
    };
    int Draw(std::mt19937& random, int low, int high)
    {
        return std::uniform_int_distribution<int>(low, high)(random);
    }
}
int GetQuestTarget(const QuestInstance& q)
{
    if (const auto* p = std::get_if<DefeatObjective>(&q.objective)) return p->count;
    if (const auto* p = std::get_if<DeliverObjective>(&q.objective)) return p->count;
    return std::get<ReachFloorObjective>(q.objective).floor;
}
std::optional<QuestInstance> GenerateQuest(QuestInstanceID id,
    QuestDifficulty difficulty, int maxFloor, std::mt19937& random)
{
    const auto index = static_cast<std::size_t>(difficulty);
    if (id == 0 || index >= 3 || maxFloor < 1) return std::nullopt;
    const auto& p = PROFILES[index];
    QuestInstance q{}; q.id = id; q.difficulty = difficulty;
    switch (Draw(random, 0, 2))
    {
    case 0:
    {
        constexpr EnemyType pool[] = { EnemyType::Chaser,EnemyType::Shooter,EnemyType::Charger };
        q.objective = DefeatObjective{ pool[Draw(random,0,2)],Draw(random,p.killMin,p.killMax) };
        break;
    }
    case 1:
    {
        const int choice = Draw(random, 0, 2);
        DeliveryItem item = choice == 0 ? DeliveryItem{ MaterialID::Jelly }
            : choice == 1 ? DeliveryItem{ MaterialID::MagicShard }
        : DeliveryItem{ ConsumableID::HealingPotion };
        q.objective = DeliverObjective{ item,Draw(random,p.deliveryMin,p.deliveryMax) };
        break;
    }
    default:
        if (p.floorMin > maxFloor) return std::nullopt;
        q.objective = ReachFloorObjective{ Draw(random,p.floorMin,std::min(p.floorMax,maxFloor)) };
        break;
    }
    const double weights[] = { p.moneyWeight,p.materialWeight,p.bothWeight };
    q.rewardKind = static_cast<QuestRewardKind>(
        std::discrete_distribution<int>(weights, weights + 3)(random));
    const bool both = q.rewardKind == QuestRewardKind::Both;
    if (q.rewardKind != QuestRewardKind::MaterialsOnly)
    {
        const int amount = Draw(random, p.moneyMin, p.moneyMax);
        q.reward.money = both ? std::max(1, amount / 2) : amount;
    }
    if (q.rewardKind != QuestRewardKind::MoneyOnly)
    {
        constexpr MaterialID pool[] = { MaterialID::Jelly,MaterialID::MagicShard };
        const int amount = Draw(random, p.materialMin, p.materialMax);
        q.reward.materials.push_back({ pool[Draw(random,0,1)],both ? std::max(1,amount / 2) : amount });
    }
    return q;
}