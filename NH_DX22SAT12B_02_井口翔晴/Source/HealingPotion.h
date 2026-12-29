#pragma once
#include "ConsumableItem.h"

class HealingPotion final:
    public ConsumableItem
{
public:
    explicit HealingPotion(float healAmount);

	bool Use(ConsumableUseContext& context) const override;

private:
	float m_healAmount;

};

