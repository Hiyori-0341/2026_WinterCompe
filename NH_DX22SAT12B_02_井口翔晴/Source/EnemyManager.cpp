#include "EnemyManager.h"
#include "EnemyChaser.h"
#include "BulletManager.h"
#include "Collision.h"
#include "DungeonMap.h"
#include "Health.h"
#include <algorithm>
#include <random>

namespace
{
	// ’e1”­•ª‚Ìƒ_ƒ[ƒW
	// •Ší‚ğì¬‚µ‚½‚ç•Ší‚©‚ç“n‚·‚æ‚¤‚É‚·‚é
	constexpr float BULLET_DAMAGE = 1.0f;

	// “G‚Ì’†S‚Ì‚‚³
	constexpr float ENEMY_HEIGHT = 0.5f;

	int RandInt(std::mt19937& rng, int lo, int hi)
	{
		return std::uniform_int_distribution<int>(lo, hi)(rng);
	}
}

void EnemyManager::Clear()
{
	m_enemies.clear();
	m_pendingDrops.clear();
}

void EnemyManager::SpawnForFloor(const DungeonMap& map, int floor, unsigned int seed)
{
	// ƒ}ƒbƒv¶¬‚Æ‚Í•Ê‚Ì—”‚ğg—p‚·‚é
	std::mt19937 rng(seed ^ 67890u);
	m_dropRng.seed(seed ^ 0x9e3779b9u);

	const auto& rooms = map.rooms;

	// 0”Ô–Ú‚ÍƒXƒ^[ƒg’n“_‚È‚Ì‚Å”ò‚Î‚·
	for (std::size_t i = 1; i < rooms.size(); ++i)
	{
		const auto& room = rooms[i];

		// ‚±‚Ì•”‰®‚É¶¬‚·‚é“G‚Ì”
		const int enemyCount = RandInt(rng, 1, 1 + floor);

		for (int j = 0; j < enemyCount; ++j)
		{
			const int x = RandInt(
							rng,room.x,room.x + room.width - 1);
			const int y = RandInt(
							rng, room.y, room.y + room.height - 1);

			auto pos = DungeonMap::TileToWorld(x, y);
			pos.y = ENEMY_HEIGHT;

			m_enemies.push_back(std::make_unique<EnemyChaser>(pos));
		}
	}
}

void EnemyManager::Update(float deltaTime, const DirectX::XMFLOAT3& playerPos, const DungeonMap& map)
{

	// ‘S‚Ä‚Ì“G‚ÌXVˆ—‚ğŒÄ‚Ô
	for (const auto& enemies : m_enemies)
	{
		enemies->Update(deltaTime, playerPos, map);
	}

	// €‚ñ‚¾“G‚ğÁ‚·
	RemoveDead();
}

void EnemyManager::Draw(const Camera& camera) const
{
	// ‘S‚Ä‚Ì“G‚Ì•`‰æˆ—‚ğŒÄ‚Ô
	for (const auto& enemies : m_enemies)
	{
		enemies->Draw(camera);
	}
}

void EnemyManager::HitBullets(BulletManager & bullets)
{
	// ’e‚ğ1”­‚¸‚Â’²‚×‚é
	for (auto& bullet: bullets.GetBullets())
	{
		// €‚ñ‚Å‚¢‚é’e‚ğ”ò‚Î‚·
		if (!bullet.IsAlive())	continue;

		for (const auto& enemies : m_enemies)
		{
			// €‚ñ‚Å‚¢‚é“G‚ğ”ò‚Î‚·
			if (!enemies->IsAlive())	continue;

			// “–‚½‚Á‚Ä‚¢‚é‚©‚ğŠm”F‚·‚é
			if (Collision::SegmentCircleXZ(
				bullet.GetPreviousPos(),
				bullet.GetPos(),
				enemies->GetPos(),
				enemies->GetRadius() + bullet.GetRadius()))
			{
				// ’e‚ğÁ‚µ‚Ä“G‚Éƒ_ƒ[ƒW‚ğ—^‚¦‚é
				bullet.Kill();
				enemies->TakeDamage(BULLET_DAMAGE);

				break;
			}
		}
	}
}

void EnemyManager::ApplyContactDamage(const DirectX::XMFLOAT3& playerPos, float playerRadius, Health& playerHealth)
{
	// “G‚ğ1‘Ì‚¸‚Â’²‚×‚é
	for (const auto& enemies : m_enemies)
	{
		// €‚ñ‚Å‚¢‚é“GAUŒ‚‚Å‚«‚È‚¢“G‚Í”ò‚Î‚·
		if (!enemies->IsAlive() || !enemies->CanAttack())	continue;

		// ƒvƒŒƒC‚â[‚Æ“G‚Ì‰~‚ªd‚È‚Á‚Ä‚¢‚©‚Ç‚¤‚©
		const auto& enemyPos = enemies->GetPos();

		float dx = enemyPos.x - playerPos.x;
		float dz = enemyPos.z - playerPos.z;

		// ’†SŠÔ‚Ì‹——£‚Ì2æ
		float distance = dx * dx + dz * dz;
		// (“G‚Ì”¼Œa + playerRadius)‚Ì2æ
		float radiusSum = enemies->GetRadius() + playerRadius;
		float radius = radiusSum * radiusSum;

		if ( distance <= radius)
		{
			playerHealth.TakeDamage(enemies->GetContactDamage());
			enemies->OnAttacked();
		}
	}
}

int EnemyManager::GetAliveCount() const
{
	// ¶‚«‚Ä‚¢‚é“G‚Ì”‚ğ”‚¦‚Ä•Ô‚·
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

	// €‚ñ‚¾“G‚ğ”z—ñ‚©‚çÁ‚·
	m_enemies.erase(std::remove_if(m_enemies.begin(), m_enemies.end(),
		[](const std::unique_ptr<Enemy>& enemy)
		{return !enemy->IsAlive(); }), m_enemies.end());

}

std::vector<DropRequest> EnemyManager::ConsumeDrops()
{
	// •Ô‚·—p‚Ì”z—ñ‚Éswap‚·‚é
	std::vector<DropRequest>swapDrops;
	m_pendingDrops.swap(swapDrops);

	return swapDrops;
}

