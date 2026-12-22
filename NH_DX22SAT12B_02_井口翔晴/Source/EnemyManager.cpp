#include "EnemyManager.h"
#include "BulletManager.h"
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
	// 弾1発分のダメージ
	// 武器を作成したら武器から渡すようにする
	constexpr float BULLET_DAMAGE = 1.0f;

	// 敵の中心の高さ
	constexpr float ENEMY_HEIGHT = 0.5f;

	int RandInt(std::mt19937& rng, int lo, int hi)
	{
		return std::uniform_int_distribution<int>(lo, hi)(rng);
	}

	constexpr float ENEMY_BULLET_DAMAGE = 3.0f;
}

EnemyManager::EnemyManager()
{
	m_enemyBullets.SetColor({ 1.0f, 0.6f, 0.1f, 1.0f });
}

void EnemyManager::Clear()
{
	m_enemies.clear();
	m_pendingDrops.clear();
	m_boss = nullptr;
	m_bossSpawned = false;
	m_enemyBullets.Clear();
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

void EnemyManager::SpawnBoss(const DungeonMap& map)
{
	for (const auto& room : map.rooms)
	{
		// 階段のタイルを含む部屋を探す
		if (map.stairsX < room.x || map.stairsX >= room.x + room.width ||
			map.stairsY < room.y || map.stairsY >= room.y + room.height) continue;

		const int cx[4] = { room.x, room.x + room.width - 1, room.x, room.x + room.width - 1 };
		const int cy[4] = { room.y, room.y, room.y + room.height - 1, room.y + room.height - 1 };

		int best = 0;
		int bestDist = -1;
		for (int i = 0; i < 4; ++i)
		{
			const int dx = cx[i] - map.stairsX;
			const int dy = cy[i] - map.stairsY;
			const int dist = dx * dx + dy * dy;
			if (dist > bestDist) { bestDist = dist; best = i; }
		}

		auto pos = DungeonMap::TileToWorld(cx[best], cy[best]);
		pos.y = ENEMY_HEIGHT;

		auto boss = EnemyFactory::Create(EnemyType::Boss, pos);
		m_boss = boss.get();
		m_enemies.push_back(std::move(boss));
		m_bossSpawned = true;
		return;
	}

	// 階段の部屋が見つからない場合は、階段が開かないままにならないよう倒した扱いにする
	m_boss = nullptr;
	m_bossSpawned = true;
}

bool EnemyManager::IsBossDefeated() const
{
	return m_bossSpawned && m_boss == nullptr;
}

void EnemyManager::Update(float deltaTime, const DirectX::XMFLOAT3& playerPos, const DungeonMap& map)
{
	// プレイヤーからの歩数の地図を、1フレームに1回だけ作って、全員で使い回す
	const std::vector<int> distanceField =
		EnemyPathing::BuildDistanceField(map, playerPos);

	const EnemyContext ctx{ deltaTime, playerPos, map, distanceField };

	for (const auto& enemy : m_enemies)
	{
		enemy->Update(ctx);
	}

	// 敵が出した弾の依頼を受け取って弾を生成する
	for (const auto& enemy : m_enemies)
	{
		for (const auto& shot : enemy->TakeShots())
		{
			m_enemyBullets.Spawn(
				shot.pos,
				shot.dir,
				shot.speed,
				shot.lifeTime,
				shot.radius);
		}
	}

	// 弾を動かして壁に当たった弾を消す
	m_enemyBullets.Update(deltaTime);
	for(auto& bullet : m_enemyBullets.GetBullets())
	{
		if (!bullet.IsAlive()) continue;
		if (DungeonCollision::IsWallAt(map, bullet.GetPos()))
		{
			bullet.Kill();
		}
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

	m_enemyBullets.Draw(camera);
}

void EnemyManager::HitBullets(BulletManager & bullets)
{
	// 弾を1発ずつ調べる
	for (auto& bullet: bullets.GetBullets())
	{
		// 死んでいる弾を飛ばす
		if (!bullet.IsAlive())	continue;

		for (const auto& enemies : m_enemies)
		{
			// 死んでいる敵を飛ばす
			if (!enemies->IsAlive())	continue;

			// 当たっているかを確認する
			if (Collision::SegmentCircleXZ(
				bullet.GetPreviousPos(),
				bullet.GetPos(),
				enemies->GetPos(),
				enemies->GetRadius() + bullet.GetRadius()))
			{
				// 弾を消して敵にダメージを与える
				bullet.Kill();
				enemies->TakeDamage(BULLET_DAMAGE);

				break;
			}
		}
	}
}

void EnemyManager::ApplyContactDamage(const DirectX::XMFLOAT3& playerPos, float playerRadius, Health& playerHealth)
{
	// 敵を1体ずつ調べる
	for (const auto& enemies : m_enemies)
	{
		// 死んでいる敵、攻撃できない敵は飛ばす
		if (!enemies->IsAlive() || !enemies->CanAttack())	continue;

		// プレイやーと敵の円が重なっていかどうか
		const auto& enemyPos = enemies->GetPos();

		float dx = enemyPos.x - playerPos.x;
		float dz = enemyPos.z - playerPos.z;

		// 中心間の距離の2乗
		float distance = dx * dx + dz * dz;
		// (敵の半径 + playerRadius)の2乗
		float radiusSum = enemies->GetRadius() + playerRadius;
		float radius = radiusSum * radiusSum;

		if ( distance <= radius)
		{
			playerHealth.TakeDamage(enemies->GetContactDamage());
			enemies->OnAttacked();
		}
	}
}

void EnemyManager::ApplyBulletDamage(const DirectX::XMFLOAT3& playerPos, float playerRadius, Health& playerHealth)
{
	for (auto& bullet : m_enemyBullets.GetBullets())
	{
		if (!bullet.IsAlive()) continue;

		if (Collision::SegmentCircleXZ(
			bullet.GetPreviousPos(),
			bullet.GetPos(),
			playerPos,
			playerRadius + bullet.GetRadius()))
		{
			bullet.Kill();
			playerHealth.TakeDamage(ENEMY_BULLET_DAMAGE);
		}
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
					enemy->GetDropMaterial()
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

