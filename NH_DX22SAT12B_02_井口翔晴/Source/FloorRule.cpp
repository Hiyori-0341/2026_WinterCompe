#include "FloorRule.h"

FloorRule MakeFloorRule(int floor)
{
	FloorRule rule;
	rule.type = RunState::GetFloorType(floor);

	switch (rule.type)
	{
	case FloorType::Normal:
		break;

	case FloorType::Boss:
		rule.spawnNormalEnemies = false;
		rule.spawnBoss = true;
		rule.unlockStairsOnBossDefeat = true;
		break;

	case FloorType::Rest:
		rule.spawnNormalEnemies = false;
		rule.spawnBoss = false;
		rule.unlockStairsOnBossDefeat = false;
		rule.canReturn = true;
		rule.requiredAdvanceConfirm = true;
		break;
	}

	return rule;
}
