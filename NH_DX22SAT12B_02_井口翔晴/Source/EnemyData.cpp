#include "EnemyData.h"

namespace
{
	// EnemyType と同じ順に書く。数値は、調整前の仮の値
	const EnemyData ENEMY_TABLE[] =
	{
		//  名前       体力  半径  速さ  気づく 接触  間隔  落とす素材             率
		{ "Chaser",    3.0f, 0.40f, 2.5f,  7,   5.0f, 1.0f, MaterialID::Jelly,      1.0f },
		{ "Shooter",   2.0f, 0.35f, 1.5f,  9,   3.0f, 1.5f, MaterialID::MagicShard, 0.6f },
		{ "Charger",   5.0f, 0.50f, 2.0f,  8,   8.0f, 1.2f, MaterialID::Jelly,      1.0f },
		{ "Boss",     30.0f, 0.80f, 2.0f, 99,  10.0f, 1.0f, MaterialID::MagicShard, 1.0f },
	};
}

const EnemyData& GetEnemyData(EnemyType type)
{
	return ENEMY_TABLE[static_cast<int>(type)];
}
