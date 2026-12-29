#pragma once

enum class ConsumableID
{
	HealingPotion,
	Count,
};

struct ConsumableData
{
	const char* name;
	float healAmount;
};

const ConsumableData* FindConsumableData(ConsumableID id);