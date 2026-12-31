#pragma once
#include <memory>
#include <vector>
#include <array>

#include "Enemy.h"
#include "Bullet.h"

class Player;
class DungeonMap;

struct CombatResult
{
	bool playerDamaged = false;
	std::array<
		int,
		static_cast<std::size_t>(EnemyType::Count)
	> defeatedByType{};

};

class CombatSystem
{
public:

	CombatResult Resolve(
		Player& player,
		const DungeonMap& map,
		const std::vector<std::unique_ptr<Enemy>>& enemies,
		std::vector<Bullet>& playerBullets,
		std::vector<Bullet>& enemyBullets);
};