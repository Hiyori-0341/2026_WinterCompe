#pragma once
#include "Inventory.h"
#include "RunResult.h"
#include "QuestData.h"
#include "RandomQuest.h"

// ŠK‘w‚Ìí—Ş
enum class FloorType
{
	Normal,
	Boss,
	Rest,
};

// ˆê‰ñ‚Ì’Tõ‚ÌŠÔAŠK‘w‚ğŒ×‚¢‚Åˆø‚«Œp‚®ó‘Ô
// ‚¿•¨‚â‰Šúƒrƒ‹ƒh‚ğ‚±‚±‚É’Ç‰Á‚·‚é
struct RunState
{
	Inventory inventory;

	int floor = 1;
	unsigned int baseSeed = 12345u;

	QuestRunRecord quests;

	int normalEnemyKills = 0;

	static constexpr int MAX_FLOOR = 6;
	static constexpr int BOSS_INTERVAL = 2;

	static FloorType GetFloorType(int floor)
	{
		return floor % BOSS_INTERVAL == 0
			? FloorType::Boss
			: FloorType::Normal;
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
		RunResult result{};

		result.end = end;
		result.reachedFloor = floor;

		// Œ‹‰Ê‚Ö“n‚·‚¿•¨‚¾‚¯‚ğ®—‚·‚é
		Inventory remaining = inventory;
		remaining.RemoveExpiredAfterRun();

		if (end == RunEnd::Died)
		{
			result.lost = remaining;
		}
		else
		{
			result.carried = remaining;
		}

		result.quests = quests;

		result.quests.reachedFloor = floor;

		result.quests.survived =
			end == RunEnd::Returned ||
			end == RunEnd::Cleared;

		result.normalEnemyKills = normalEnemyKills;

		return result;
	}


};