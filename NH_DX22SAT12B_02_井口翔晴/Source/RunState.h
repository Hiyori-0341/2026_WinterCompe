#pragma once
#include "Inventory.h"
#include "RunResult.h"

// ŠK‘w‚ÌŽí—Þ
enum class FloorType
{
	Normal,
	Boss,
	Rest,
};

// ˆê‰ñ‚Ì’Tõ‚ÌŠÔAŠK‘w‚ðŒ×‚¢‚Åˆø‚«Œp‚®ó‘Ô
// Ž‚¿•¨‚â‰Šúƒrƒ‹ƒh‚ð‚±‚±‚É’Ç‰Á‚·‚é
struct RunState
{
	Inventory inventory;

	int floor = 1;
	unsigned int baseSeed = 12345u;

	static constexpr int MAX_FLOOR = 6;
	static constexpr int BOSS_INTERVAL = 2;

	static FloorType GetFloorType(int floor)
	{
		if (floor % BOSS_INTERVAL == 0)											return FloorType::Boss;
		if (floor > 1 && floor < MAX_FLOOR && (floor - 1) % BOSS_INTERVAL == 0) return FloorType::Rest;
		return FloorType::Normal;
	}

	unsigned int GetSeed(int forFloor) const
	{
		return baseSeed + static_cast<unsigned int>(forFloor) * 1000u;
	}

	bool IsLastFloor() const
	{
		return floor >= MAX_FLOOR;
	}

	RunResult MakeResult(RunEnd end) const
	{
		RunResult result;
		result.end = end;
		result.reachedFloor = floor;
		if (end == RunEnd::Died)	result.lost = inventory;
		else						result.carried = inventory;

		return result;
	}
};