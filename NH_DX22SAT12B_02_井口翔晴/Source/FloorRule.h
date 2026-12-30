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

	// 全階層共通の武器配置数
	int weaponCountMin = 1;
	int weaponCountMax = 3;

	// 消耗品の配置数
	int consumableCount = 0;
};

FloorRule MakeFloorRule(FloorType type);
