#include "SuspendSystem.h"
#include "SaveSystem.h"
#include "SceneGame.h"
#include "GameSession.h"
#include "EnemyChaser.h"
#include "EnemyShooter.h"
#include "EnemyCharger.h"
#include "BossSlime.h"
#include "EnemyFactory.h"
#include <Windows.h>
#include <fstream>
#include <sstream>

// 現在のゲーム状態を中断データに変換する
SuspendData SuspendSystem::Capture(const SceneGame& g, const GameSession& session)
{
    SuspendData d;
    // 探索中フラグを解除した状態のセッションを保存する
    GameSession copy = session;
    copy.m_runInProgress = false;
    d.session = SaveSystem::Serialize(copy);
    d.floor = g.m_run.floor;
    d.seed = g.m_run.baseSeed;
    d.area = static_cast<int>(g.m_floorRule.type);
    d.normalKills = g.m_run.normalEnemyKills;
    d.quests = g.m_run.quests;
    for (int i = 0; i < static_cast<int>(MaterialID::Count); ++i)
    {
        d.inventory.materials.push_back(g.m_run.inventory.GetMaterialCount(static_cast<MaterialID>(i)));
    }
    for (int i = 0; i < static_cast<int>(ConsumableID::Count); ++i)
    {
        d.inventory.consumables.push_back(g.m_run.inventory.GetConsumableCount(static_cast<ConsumableID>(i)));
    }

    // 装備・初期武器・ドロップ武器で共通の保存処理
    auto weapon = [](const WeaponInstance& w)
    {
        SuspendWeapon saved;
        saved.id = static_cast<int>(w.m_id);
        saved.stats = w.m_stats;
        saved.loadedAmmo = w.m_loadedAmmo;
        saved.reserveAmmo = w.m_reserveAmmo;
        saved.infiniteReserveAmmo = w.m_infiniteReserveAmmo;
        saved.reloadTimer = w.m_reloadTimer;
        return saved;
    };
    auto health = [](const Health& h)
    {
        return SuspendHealth{h.m_max, h.m_current};
    };

    // プレイヤーの状態
    const auto& p = g.m_player;
    d.position = p.m_transform.GetPos();
    d.rotation = p.m_transform.GetRotation();
    d.scale = p.m_transform.GetScale();
    d.health = health(p.m_health);
    d.weapon = weapon(p.m_weapon);
    d.baseWeapon = weapon(p.m_baseWeapon);
    d.aimYaw = p.m_aimYaw;
    d.fireTimer = p.m_fireTimer;
    d.invincibleTimer = p.m_invincibleTimer;
    d.playerShots = p.m_pendingShots;
    d.elapsed = g.m_elapsed;

    // ダンジョンの生成結果と階層の状態
    const auto& w = g.m_floorWorld;
    const auto& map = w.m_map;
    d.width = map.m_width;
    d.height = map.m_height;
    for (auto tile : map.m_tiles)
    {
        d.tiles.push_back(static_cast<int>(tile));
    }
    d.rooms = map.rooms;
    d.startX = map.startX;
    d.startY = map.startY;
    d.stairsX = map.stairsX;
    d.stairsY = map.stairsY;
    d.gateActive = w.m_returnGate.m_active;
    d.gateX = w.m_returnGate.m_tileX;
    d.gateY = w.m_returnGate.m_tileY;
    d.bossX = w.m_bossSpawnX;
    d.bossY = w.m_bossSpawnY;
    d.stairsUnlocked = g.m_stairsUnlocked;

    // 敵の状態とドロップ抽選の乱数状態
    const auto& manager = g.m_enemies;
    d.bossSpawned = manager.m_bossSpawned;
    d.enemyShots = manager.m_pendingShots;
    std::ostringstream rng;
    rng << manager.m_dropRng;
    d.dropRandom = rng.str();
    for (const auto& ptr : manager.m_enemies)
    {
        const auto& e = *ptr;
        SuspendEnemy saved;
        if (manager.m_boss == ptr.get())
        {
            d.bossIndex = static_cast<int>(d.enemies.size());
        }
        saved.type = static_cast<int>(e.GetType());
        saved.position = e.m_pos;
        saved.color = e.m_color;
        saved.health = health(e.m_health);
        saved.attackTimer = e.m_attackTimer;
        saved.shots = e.m_pendingShots;
        if (const auto* a = dynamic_cast<const EnemyChaser*>(&e))
        {
            saved.noticed = a->m_noticed;
        }
        if (const auto* a = dynamic_cast<const EnemyShooter*>(&e))
        {
            saved.noticed = a->m_noticed;
            saved.aiming = a->m_aiming;
            saved.aimTimer = a->m_aimTimer;
            saved.cooldown = a->m_cooldown;
        }
        if (const auto* a = dynamic_cast<const EnemyCharger*>(&e))
        {
            saved.state = static_cast<int>(a->m_state);
            saved.stateTimer = a->m_stateTimer;
            saved.dashDirection = a->m_dashDir;
        }
        if (const auto* a = dynamic_cast<const BossSlime*>(&e))
        {
            saved.state = static_cast<int>(a->m_stage);
            saved.stateTimer = a->m_stageTimer;
            saved.timing = a->m_timing;
            saved.firstWait = a->m_firstWaitSeconds;
            saved.attack = a->m_attack;
        }
        d.enemies.push_back(saved);
    }

    // 地面に落ちているアイテムと未生成のドロップ
    auto drop = [&](const DirectX::XMFLOAT3& pos, const InventoryItem& item)
    {
        SuspendDrop saved;
        saved.position = pos;
        saved.kind = static_cast<int>(item.index());
        if (const auto* v = std::get_if<MaterialID>(&item))
        {
            saved.item = static_cast<int>(*v);
        }
        else if (const auto* v = std::get_if<ConsumableID>(&item))
        {
            saved.item = static_cast<int>(*v);
        }
        else
        {
            saved.weapon = weapon(std::get<WeaponInstance>(item));
        }
        return saved;
    };
    for (const auto& item : g.m_drops.m_items)
    {
        auto saved = drop(item.pos, item.item);
        saved.id = item.id;
        saved.age = item.age;
        d.drops.push_back(saved);
    }
    for (const auto& item : manager.m_pendingDrops)
    {
        d.pendingDrops.push_back(drop(item.pos, item.item));
    }
    d.nextDropID = g.m_drops.m_nextDropID;

    // 発射済みの弾と照準の状態
    auto bullets = [](const BulletManager& m)
    {
        std::vector<SuspendBullet> saved;
        for (const auto& b : m.m_bullets)
        {
            saved.push_back({b.m_pos, b.m_previousPos, b.m_velocity, b.m_life, b.m_radius, b.m_damage});
        }
        return saved;
    };
    d.playerBullets = bullets(g.m_playerBullets);
    d.enemyBullets = bullets(g.m_enemyBullets);
    d.aimOffset = g.m_playerInput.m_offset;
    d.aimTarget = g.m_playerInput.m_target;
    d.aimDevice = static_cast<int>(g.m_playerInput.m_device);
    d.aimValid = g.m_playerInput.m_valid;
    return d;
}

// 保存が成功した場合のみ探索中フラグを解除する
bool SuspendSystem::Save(const SceneGame& game,
                         GameSession& session,
                         std::string& error,
                         const std::filesystem::path& path)
{
    error.clear();
    try
    {
        if (!game.m_initialized || !session.m_runInProgress || game.m_player.GetHealth().IsDead())
        {
            throw std::runtime_error("Cannot suspend now.");
        }
        if (!Write(Capture(game, session), error, path))
        {
            return false;
        }
        session.m_runInProgress = false;
        return true;
    }
    catch (const std::exception& e)
    {
        error = e.what();
        return false;
    }
}

// 中断データからゲーム状態を復元する
bool SuspendSystem::Restore(SceneGame& g, const SuspendData& d, std::string& error)
{
    try
    {
        if (!g.m_initialized)
        {
            throw std::runtime_error("Scene initialization failed; suspend data was kept.");
        }
        SuspendData validated;
        if (!DecodeSuspendData(EncodeSuspendData(d), validated, error))
        {
            return false;
        }

        // 初期化で弾数をリセットせず、中断時の状態をそのまま復元する
        auto weapon = [](const SuspendWeapon& saved)
        {
            WeaponInstance w;
            w.m_id = static_cast<WeaponID>(saved.id);
            w.m_stats = saved.stats;
            w.m_loadedAmmo = saved.loadedAmmo;
            w.m_reserveAmmo = saved.reserveAmmo;
            w.m_infiniteReserveAmmo = saved.infiniteReserveAmmo;
            w.m_reloadTimer = saved.reloadTimer;
            return w;
        };
        auto health = [](Health& h, const SuspendHealth& saved)
        {
            h.m_max = saved.maximum;
            h.m_current = saved.current;
        };

        // 探索情報と所持品
        g.m_run.floor = d.floor;
        g.m_run.baseSeed = d.seed;
        g.m_run.normalEnemyKills = d.normalKills;
        g.m_run.quests = d.quests;
        g.m_run.inventory.Clear();
        for (std::size_t i = 0; i < d.inventory.materials.size(); ++i)
        {
            if (d.inventory.materials[i])
            {
                g.m_run.inventory.AddMaterial(static_cast<MaterialID>(i), d.inventory.materials[i]);
            }
        }
        for (std::size_t i = 0; i < d.inventory.consumables.size(); ++i)
        {
            if (d.inventory.consumables[i])
            {
                g.m_run.inventory.AddConsumable(static_cast<ConsumableID>(i), d.inventory.consumables[i]);
            }
        }
        g.m_floorRule = MakeFloorRule(static_cast<FloorType>(d.area));

        // ダンジョンの生成結果と階層の状態
        auto& w = g.m_floorWorld;
        auto& map = w.m_map;
        map = DungeonMap(d.width, d.height);
        for (std::size_t i = 0; i < d.tiles.size(); ++i)
        {
            map.m_tiles[i] = static_cast<TileType>(d.tiles[i]);
        }
        map.rooms = d.rooms;
        map.startX = d.startX;
        map.startY = d.startY;
        map.stairsX = d.stairsX;
        map.stairsY = d.stairsY;
        w.m_returnGate.Clear();
        if (d.gateActive)
        {
            w.m_returnGate.Place(d.gateX, d.gateY);
        }
        w.m_bossSpawnX = d.bossX;
        w.m_bossSpawnY = d.bossY;
        g.m_stairsUnlocked = d.stairsUnlocked;

        // 現在の装備と弾切れ時の初期武器を個別に復元する
        auto& p = g.m_player;
        p.m_transform.SetPos(d.position);
        p.m_transform.SetRotation(d.rotation);
        p.m_transform.SetScale(d.scale);
        health(p.m_health, d.health);
        p.m_weapon = weapon(d.weapon);
        p.m_baseWeapon = weapon(d.baseWeapon);
        p.m_aimYaw = d.aimYaw;
        p.m_fireTimer = d.fireTimer;
        p.m_invincibleTimer = d.invincibleTimer;
        p.m_pendingShots = d.playerShots;
        g.m_elapsed = d.elapsed;
        g.m_deadTimer = 0;

        // 敵の種類に対応する状態を復元する
        auto& manager = g.m_enemies;
        manager.Clear();
        for (const auto& saved : d.enemies)
        {
            auto ptr = EnemyFactory::Create(static_cast<EnemyType>(saved.type), saved.position);
            if (!ptr)
            {
                throw std::runtime_error("Enemy restoration failed.");
            }
            auto& e = *ptr;
            e.m_pos = saved.position;
            e.m_color = saved.color;
            health(e.m_health, saved.health);
            e.m_attackTimer = saved.attackTimer;
            e.m_pendingShots = saved.shots;
            if (auto* a = dynamic_cast<EnemyChaser*>(&e))
            {
                a->m_noticed = saved.noticed;
            }
            if (auto* a = dynamic_cast<EnemyShooter*>(&e))
            {
                a->m_noticed = saved.noticed;
                a->m_aiming = saved.aiming;
                a->m_aimTimer = saved.aimTimer;
                a->m_cooldown = saved.cooldown;
            }
            if (auto* a = dynamic_cast<EnemyCharger*>(&e))
            {
                a->m_state = static_cast<EnemyCharger::State>(saved.state);
                a->m_stateTimer = saved.stateTimer;
                a->m_dashDir = saved.dashDirection;
            }
            if (auto* a = dynamic_cast<BossSlime*>(&e))
            {
                a->m_stage = static_cast<BossStage>(saved.state);
                a->m_stageTimer = saved.stateTimer;
                a->m_timing = saved.timing;
                a->m_firstWaitSeconds = saved.firstWait;
                a->m_attack = saved.attack;
            }
            manager.m_enemies.push_back(std::move(ptr));
        }
        manager.m_bossSpawned = d.bossSpawned;
        manager.m_boss = d.bossIndex < 0 ? nullptr : manager.m_enemies[d.bossIndex].get();
        manager.m_pendingShots = d.enemyShots;
        std::istringstream rng(d.dropRandom);
        rng >> manager.m_dropRng;

        // ドロップ武器も中断前の弾数を維持する
        auto item = [&](const SuspendDrop& saved) -> InventoryItem
        {
            if (saved.kind == 0)
            {
                return static_cast<MaterialID>(saved.item);
            }
            if (saved.kind == 1)
            {
                return static_cast<ConsumableID>(saved.item);
            }
            return weapon(saved.weapon);
        };
        g.m_drops.Clear();
        for (const auto& saved : d.drops)
        {
            g.m_drops.m_items.push_back({saved.id, saved.position, item(saved), saved.age});
        }
        g.m_drops.m_nextDropID = d.nextDropID;
        for (const auto& saved : d.pendingDrops)
        {
            manager.m_pendingDrops.push_back({saved.position, item(saved)});
        }

        // 発射済みの弾を復元する
        auto bullets = [](BulletManager& m, const std::vector<SuspendBullet>& saved)
        {
            m.Clear();
            for (const auto& s : saved)
            {
                Bullet b(ShotRequest{});
                b.m_pos = s.position;
                b.m_previousPos = s.previous;
                b.m_velocity = s.velocity;
                b.m_life = s.life;
                b.m_radius = s.radius;
                b.m_damage = s.damage;
                m.m_bullets.push_back(b);
            }
        };
        bullets(g.m_playerBullets, d.playerBullets);
        bullets(g.m_enemyBullets, d.enemyBullets);
        g.m_playerInput.m_offset = d.aimOffset;
        g.m_playerInput.m_target = d.aimTarget;
        g.m_playerInput.m_device = static_cast<AimDevice>(d.aimDevice);
        g.m_playerInput.m_valid = d.aimValid;

        // 復元した状態に合わせて表示を更新する
        g.m_menu.Close();
        g.m_weaponStatusWindow.Close();
        g.m_camera.SetTargetPos(d.position);
        g.m_camera.Update();
        g.m_hud.Update(0, p.m_health, g.m_run.floor,
        g.m_player.GetEquipmentWeapon());
        g.m_hud.ResetBossHealth();
        g.m_hud.UpdateBossHealth(0, manager.GetBossHealthInfo());
        return true;
    }
    catch (const std::exception& e)
    {
        error = e.what();
        return false;
    }
}
