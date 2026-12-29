#include "FloorRule.h"

FloorRule MakeFloorRule(FloorType type)
{
	FloorRule rule;
	rule.type = type;

	switch (rule.type)
	{
	case FloorType::Normal:
		rule.floorItemCount = 3;
		break;

	case FloorType::Boss:
		rule.spawnNormalEnemies = false;
		rule.spawnBoss = true;
		rule.unlockStairsOnBossDefeat = true;
		rule.floorItemCount = 0;
		break;

	case FloorType::Rest:
		rule.spawnNormalEnemies = false;
		rule.spawnBoss = false;
		rule.unlockStairsOnBossDefeat = false;
		rule.canReturn = true;
		rule.requiredAdvanceConfirm = true;
		rule.floorItemCount = 0;
		break;
	}

	return rule;
}
