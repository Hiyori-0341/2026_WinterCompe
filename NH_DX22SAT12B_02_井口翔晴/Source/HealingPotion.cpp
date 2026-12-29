#include "HealingPotion.h"
#include "Health.h"

HealingPotion::HealingPotion(float healAmount)
    : m_healAmount(healAmount)
{
}

bool HealingPotion::Use(
    ConsumableUseContext& context) const
{
    Health& health = context.health;

    if (health.IsDead() ||
        health.Get() >= health.GetMax() ||
        m_healAmount <= 0.0f)
    {
        return false;
    }

    const float previous = health.Get();

    health.Heal(m_healAmount);

    return health.Get() > previous;
}