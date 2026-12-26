#include "EnemyFactory.h"
#include "EnemyChaser.h"
#include "EnemyCharger.h"
#include "EnemyShooter.h"
#include "BossSlime.h"

// 新しい敵を作ったら、ここに #include を足す

std::unique_ptr<Enemy> EnemyFactory::Create(EnemyType type, const DirectX::XMFLOAT3& pos)
{
	// 敵の種類ごとに生成するクラスを変える
	switch (type)
	{
	case EnemyType::Chaser:		return std::make_unique<EnemyChaser>(pos);		break;
	case EnemyType::Charger:	return std::make_unique<EnemyCharger>(pos);		break;
	case EnemyType::Shooter:	return std::make_unique<EnemyShooter>(pos);		break;
	case EnemyType::Boss:		return std::make_unique<BossSlime>(pos);		break;

	// TODO(敵を作るたびに): case EnemyType::Shooter / Charger / Boss をここに足す
	default:
		break;
	}

	// まだ作っていない種類は仮に Chaser にする(テーブルに先に書いても、落ちないようにする)
	return std::make_unique<EnemyChaser>(pos);
}
