#pragma once
#include "Inventory.h"
#include "RunResult.h"

// ˆê‰ñ‚Ì’Tõ‚ÌŠÔAŠK‘w‚ğŒ×‚¢‚Åˆø‚«Œp‚®ó‘Ô
// ‚¿•¨‚â‰Šúƒrƒ‹ƒh‚ğ‚±‚±‚É’Ç‰Á‚·‚é
struct RunState
{
	Inventory inventory;

	int floor = 1;
	unsigned int baseSeed = 12345u;

	static constexpr int MAX_FLOOR = 15;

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