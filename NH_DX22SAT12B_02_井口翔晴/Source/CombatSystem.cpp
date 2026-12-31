#include "CombatSystem.h"
#include "Player.h"
#include "Collision.h"
#include "DungeonCollision.h"

namespace
{
    using EnemyList =
        std::vector<std::unique_ptr<Enemy>>;

    using BulletList = std::vector<Bullet>;

    // ’e‚Æ•Ç
    void CheckBulletWalls(
        BulletList& bullets,
        const DungeonMap& map)
    {
        for (auto& bullet : bullets)
        {
            if (!bullet.IsAlive()) continue;

            if (DungeonCollision::IsWallAt(
                map, bullet.GetPos()))
            {
                bullet.Kill();
            }
        }
    }

    // ƒvƒŒƒCƒ„[’e‚Æ“G
    void CheckPlayerBullets(
        BulletList& bullets,
        const EnemyList& enemies,
        CombatResult& result)
    {
        for (auto& bullet : bullets)
        {
            if (!bullet.IsAlive()) continue;

            for (const auto& enemy : enemies)
            {
                if (!enemy->IsAlive()) continue;

                const bool hit =
                    Collision::SegmentCircleXZ(
                        bullet.GetPreviousPos(),
                        bullet.GetPos(),
                        enemy->GetPos(),
                        enemy->GetRadius() +
                        bullet.GetRadius());

                if (!hit) continue;

                bullet.Kill();
                enemy->TakeDamage(
                    bullet.GetDamage());

                // ƒ‹[ƒvæ“ª‚Å¶‘¶Šm”FÏ‚İ‚È‚Ì‚ÅA
                // ‚±‚±‚Å€–S‚µ‚½ê‡‚¾‚¯1‰ñ”‚¦‚é
                if (!enemy->IsAlive())
                {
                    const auto index =
                        static_cast<std::size_t>(enemy->GetType());

                    if (index < result.defeatedByType.size())
                    {
                        ++result.defeatedByType[index];
                    }
                }

                // ’Êí’e‚Í1‘Ì‚É–½’†‚µ‚½‚çI—¹
                break;
            }
        }
    }

    // “G‚ÆƒvƒŒƒCƒ„[‚ÌÚG
    bool CheckEnemyContact(
        Player& player,
        const EnemyList& enemies)
    {
        const auto playerPos =
            player.GetTransform().GetPos();

        for (const auto& enemy : enemies)
        {
            if (!enemy->IsAlive() ||
                !enemy->CanAttack())
            {
                continue;
            }

            const auto& enemyPos = enemy->GetPos();

            const float dx =
                enemyPos.x - playerPos.x;

            const float dz =
                enemyPos.z - playerPos.z;

            const float radiusSum =
                enemy->GetRadius() +
                player.GetRadius();

            if (dx * dx + dz * dz >
                radiusSum * radiusSum)
            {
                continue;
            }

            if (player.TakeDamage(
                enemy->GetContactDamage()))
            {
                // ”í’e‚ª¬—§‚µ‚½ê‡‚¾‚¯ŠÔŠu‚ğƒŠƒZƒbƒg
                enemy->OnAttacked();
                return true;
            }
        }

        return false;
    }

    // “G’e‚ÆƒvƒŒƒCƒ„[
    bool CheckEnemyBullets(
        Player& player,
        BulletList& bullets)
    {
        const auto playerPos =
            player.GetTransform().GetPos();

        for (auto& bullet : bullets)
        {
            if (!bullet.IsAlive()) continue;

            const bool hit =
                Collision::SegmentCircleXZ(
                    bullet.GetPreviousPos(),
                    bullet.GetPos(),
                    playerPos,
                    player.GetRadius() +
                    bullet.GetRadius());

            if (!hit) continue;

            if (player.TakeDamage(
                bullet.GetDamage()))
            {
                bullet.Kill();
                return true;
            }
        }

        return false;
    }
}
    
CombatResult CombatSystem::Resolve(
    Player& player,
    const DungeonMap& map,
    const std::vector<std::unique_ptr<Enemy>>& enemies,
    std::vector<Bullet>& playerBullets,
    std::vector<Bullet>& enemyBullets)
{
	CombatResult result;

    // •Ç‚É“–‚½‚Á‚½’e‚ÍƒLƒƒƒ‰ƒNƒ^[”»’è‚©‚çœŠO
	CheckBulletWalls(playerBullets, map);
	CheckBulletWalls(enemyBullets, map);

    CheckPlayerBullets(
        playerBullets,
        enemies,
        result);

    // –³“G’†‚Ì“G’e‚Í’Ê‰ß‚³‚¹‚é
    if (player.GetHealth().IsDead() ||
        player.IsInvincible())
    {
        return result;
	}

    // ÚGƒ_ƒ[ƒW‚ğ—Dæ‚·‚é
    result.playerDamaged =
        CheckEnemyContact(player, enemies);

    if (!result.playerDamaged)
    {
        result.playerDamaged =
			CheckEnemyBullets(player, enemyBullets);
    }

	return result;
}
