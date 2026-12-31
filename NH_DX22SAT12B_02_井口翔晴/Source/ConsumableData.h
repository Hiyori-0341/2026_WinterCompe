#pragma once

enum class ConsumableID
{
	HealingPotion,
	EmergencyHealingPotion,
	Count,
};

struct ConsumableData
{
	const char* name;
	float healAmount;

	// ’TõI—¹Œã‚É‚¿‰z‚¹‚é‚©
	bool expiresAfterRun = false;
};

const ConsumableData* FindConsumableData(ConsumableID id);