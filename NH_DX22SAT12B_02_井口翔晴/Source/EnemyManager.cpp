#include "EnemyManager.h"
#include "Collision.h"
#include "DungeonMap.h"
#include "Health.h"
#include "EnemyData.h"
#include "EnemyFactory.h"
#include "EnemyContext.h"
#include "EnemyPathing.h"
#include "DungeonCollision.h"
#include <algorithm>
#include <random>

namespace
{
	struct SpawnRule { EnemyType type; int minFloor; int maxFloor; int weight; };

	// テスト用の階層設定(ボス間隔2)に合わせた値。完成時は 3 / 5 に戻す
	const SpawnRule SPAWN_RULES[] =
	{
		{ EnemyType::Chaser,  1, 99,  10 },
		{ EnemyType::Shooter, 1, 99,  10 },
		{ EnemyType::Charger, 1, 99,  10 },
	};

	bool IsActive(const SpawnRule& r, int floor)
	{
		return floor >= r.minFloor && floor <= r.maxFloor;
	}

	// その階層で有効なルールの重みで、種類を1つ選ぶ
	EnemyType PickType(int floor, std::mt19937& rng)
	{
		int total = 0;
		for (const SpawnRule& r : SPAWN_RULES)
			if (IsActive(r, floor)) total += r.weight;
		if (total <= 0) return EnemyType::Chaser;

		int roll = std::uniform_int_distribution<int>(0, total - 1)(rng);
		for (const SpawnRule& r : SPAWN_RULES)
		{
			if (!IsActive(r, floor)) continue;
			if (roll < r.weight) return r.type;
			roll -= r.weight;
		}
		return EnemyType::Chaser;
	}
}

namespace
{

	// 敵の中心の高さ
	constexpr float ENEMY_HEIGHT = 0.5f;

	int RandInt(std::mt19937& rng, int lo, int hi)
	{
		return std::uniform_int_distribution<int>(lo, hi)(rng);
	}

}

EnemyManager::EnemyManager()
{

}

void EnemyManager::Clear()
{
	m_enemies.clear();
	m_pendingDrops.clear();
	m_pendingShots.clear();

	m_boss = nullptr;
	m_bossSpawned = false;

}

void EnemyManager::SpawnForFloor(const DungeonMap& map, int floor, unsigned int seed)
{
	// マップ生成とは別の乱数を使用する
	std::mt19937 rng(seed ^ 67890u);
	m_dropRng.seed(seed ^ 0x9e3779b9u);

	const auto& rooms = map.rooms;

	// 0番目はスタート地点なので飛ばす
	for (std::size_t i = 1; i < rooms.size(); ++i)
	{
		const auto& room = rooms[i];

		// この部屋に生成する敵の数
		const int enemyCount = RandInt(rng, 1, 1 + floor);

		for (int j = 0; j < enemyCount; ++j)
		{
			const int x = RandInt(
							rng,room.x,room.x + room.width - 1);
			const int y = RandInt(
							rng, room.y, room.y + room.height - 1);

			auto pos = DungeonMap::TileToWorld(x, y);
			pos.y = ENEMY_HEIGHT;

			const EnemyType type = PickType(floor, rng);
			m_enemies.push_back(EnemyFactory::Create(type, pos));
		}
	}
}


void EnemyManager::SpawnBoss(const DirectX::XMFLOAT3& position)
{
	auto pos = position;
	pos.y = ENEMY_HEIGHT;

	auto boss = EnemyFactory::Create(EnemyType::Boss, pos);

	m_boss = boss.get();
	m_enemies.push_back(std::move(boss));

	m_bossSpawned = true;
}

bool EnemyManager::IsBossDefeated() const
{
	return m_bossSpawned && m_boss == nullptr;
}

void EnemyManager::Update(
	float deltaTime, 
	const DirectX::XMFLOAT3& playerPos, 
	const DungeonMap& map)
{
	// プレイヤーからの歩数の地図を、1フレームに1回だけ作って、全員で使い回す
	const std::vector<int> distanceField =
		EnemyPathing::BuildDistanceField(map, playerPos);

	const EnemyContext ctx{ 
		deltaTime, 
		playerPos,
		map,
		distanceField };

	// 敵の行動を更新
	for (const auto& enemy : m_enemies)
	{
		enemy->Update(ctx);
	}

	// 敵が出した弾の依頼を受け取って弾を生成する
	for (const auto& enemy : m_enemies)
	{
		auto shots = enemy->TakeShots();

		// 死亡している敵の依頼は生成せずに破棄する
		if (!enemy->IsAlive())
		{
			continue;
		}

		m_pendingShots.insert(
			m_pendingShots.end(),
			shots.begin(),
			shots.end());
	}


	RemoveDead();
}

void EnemyManager::Draw(const Camera& camera) const
{
	// 全ての敵の描画処理を呼ぶ
	for (const auto& enemies : m_enemies)
	{
		enemies->Draw(camera);
	}

}

int EnemyManager::GetAliveCount() const
{
	// 生きている敵の数を数えて返す
	int AliveEnemyCount = 0;

	for (const auto& enemies : m_enemies)
	{
		if (enemies->IsAlive())
			AliveEnemyCount++;
	}

	return AliveEnemyCount;
}

const std::vector<std::unique_ptr<Enemy>>& EnemyManager::GetEnemies() const
{
	return m_enemies;
}

std::vector<ShotRequest> EnemyManager::ConsumeShots()
{
	std::vector<ShotRequest> shots;
	m_pendingShots.swap(shots);

	return shots;
}

BossHealthInfo EnemyManager::GetBossHealthInfo() const
{
	BossHealthInfo info;

	if (m_boss == nullptr || !m_boss->IsAlive())
	{
		return info;
	}

	const Health& health = m_boss->GetHealth();

	info.visible = true;
	info.current = health.Get();
	info.maximum = health.GetMax();


	return info;
}

void EnemyManager::RemoveDead()
{
	// 死んだ敵を削除する前にドロップの抽選を行う
	std::uniform_real_distribution<float>  distribution(0.0f, 1.0f);

	for (const auto& enemy : m_enemies)
	{
		if (!enemy->IsAlive())
		{
			if ( enemy.get() == m_boss)
			{
				m_boss = nullptr;
			}

			if (distribution(m_dropRng) < enemy->GetDropRate())
			{
				m_pendingDrops.push_back({
					enemy->GetPos(),
					InventoryItem{ enemy->GetDropMaterial() }
					});
			}
		}
	}

	// 死んだ敵を配列から消す
	m_enemies.erase(std::remove_if(m_enemies.begin(), m_enemies.end(),
		[](const std::unique_ptr<Enemy>& enemy)
		{return !enemy->IsAlive(); }), m_enemies.end());

}

std::vector<DropRequest> EnemyManager::ConsumeDrops()
{
	// 返す用の配列にswapする
	std::vector<DropRequest>swapDrops;
	m_pendingDrops.swap(swapDrops);

	return swapDrops;
}

