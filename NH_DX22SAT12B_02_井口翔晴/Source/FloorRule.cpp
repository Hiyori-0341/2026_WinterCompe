#include "FloorRule.h"

FloorRule MakeFloorRule(FloorType type)
{
	FloorRule rule;
	rule.type = type;

	switch (rule.type)
	{
	case FloorType::Normal:
		rule.consumableCount = 3;
		break;

	case FloorType::Boss:
		rule.spawnNormalEnemies = false;
		rule.spawnBoss = true;
		rule.unlockStairsOnBossDefeat = true;
		rule.consumableCount = 0;
		rule.weaponCountMin = 0;
		rule.weaponCountMax = 0;
		break;

	case FloorType::Rest:
		rule.spawnNormalEnemies = false;
		rule.spawnBoss = false;
		rule.unlockStairsOnBossDefeat = false;
		rule.canReturn = true;
		rule.requiredAdvanceConfirm = true;
		rule.consumableCount = 0;
		rule.weaponCountMin = 0;
		rule.weaponCountMax = 0;
		break;
	}

	return rule;
}
