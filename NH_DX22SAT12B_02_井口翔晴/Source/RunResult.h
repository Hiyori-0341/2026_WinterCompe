#ifndef __RUN_RESULT_H__
#define __RUN_RESULT_H__

#include "Inventory.h"
#include <optional>
#include "QuestData.h"
#include "RandomQuest.h"

enum class RunEnd
{
	Cleared,		 //最終階層を攻略した
	Returned,		 //期間ゲートで戻った
	Died			 //力尽きた
};

struct RunResult
{
	RunEnd end = RunEnd::Died;
	int reachedFloor = 1;
	Inventory carried;			//持ち帰ったアイテム
	Inventory lost;				//探索中に失ったアイテム

	QuestRunRecord quests;

	int normalEnemyKills = 0;
};

#endif
