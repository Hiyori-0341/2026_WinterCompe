#pragma once
#include <memory>
#include <vector>

#include "Enemy.h"
#include "Bullet.h"

class Player;
class DungeonMap;

struct CombatResult
{
	bool playerDamaged = false;
	int normalEnemiesDefeated = 0;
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