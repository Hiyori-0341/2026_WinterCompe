#include "ConsumableFactory.h"
#include "HealingPotion.h"

std::unique_ptr<ConsumableItem>
ConsumableFactory::Create(ConsumableID id)
{
    const ConsumableData* data =
        FindConsumableData(id);

    if (data == nullptr)
    {
        return nullptr;
    }

    switch (id)
    {
    case ConsumableID::HealingPotion:
        return std::make_unique<HealingPotion>(
            data->healAmount);
    case ConsumableID::EmergencyHealingPotion:
        return std::make_unique<HealingPotion>(
            data->healAmount);
    default:
        return nullptr;
    }
}