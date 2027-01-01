#pragma once
#include <vector>
#include <memory>
#include <random>
#include <DirectXMath.h>
#include "Enemy.h"
#include "DropItem.h"
#include "ShotRequest.h"
#include "BossHealthInfo.h"

class Camera;
class DungeonMap;
class Health;

// 1階層分の敵をまとめて管理する
// 生成、更新、描画、弾との当たり判定、接触ダメージ、死んだ敵の削除を行う
class EnemyManager
{
    friend class SuspendSystem;
public:
	EnemyManager();

	//全員消す
	void Clear();

	// 階層の敵を配置する
	// 部屋ごとに数体、最初の部屋には置かない
	// seedを同じにすることで同じ配置になる
	void SpawnForFloor(const DungeonMap& map, int floor, unsigned int seed);

	void SpawnBoss(const DirectX::XMFLOAT3& position);
	bool IsBossDefeated() const;


	void Update(float deltaTime, const DirectX::XMFLOAT3& playerPos, const DungeonMap& map);

	void Draw(const Camera& camera) const;

	int GetAliveCount() const;

	const std::vector<std::unique_ptr<Enemy>>&
		GetEnemies() const;

	std::vector<ShotRequest> ConsumeShots();

	BossHealthInfo GetBossHealthInfo() const;

private:
	void RemoveDead();

private:
	std::vector<ShotRequest> m_pendingShots;

private:
	std::vector<std::unique_ptr<Enemy>> m_enemies;

public:
	std::vector<DropRequest> ConsumeDrops();

private:
	std::vector<DropRequest> m_pendingDrops;
	std::mt19937 m_dropRng;

private:
	const Enemy* m_boss = nullptr;
	bool m_bossSpawned = false;
};