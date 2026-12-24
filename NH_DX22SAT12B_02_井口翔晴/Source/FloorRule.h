#pragma once
#include "RunState.h"

struct FloorRule
{
	FloorType type = FloorType::Normal;

	bool spawnNormalEnemies = true;
	bool spawnBoss = false;

	bool unlockStairsOnBossDefeat = false;

	bool canReturn = false;
	bool requiredAdvanceConfirm = false;
};

FloorRule MakeFloorRule(FloorType type);
