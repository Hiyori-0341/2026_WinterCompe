#include "SuspendData.h"
#include "SaveSystem.h"
#include "GameSession.h"
#include "RunState.h"
#include "json.hpp"
#include <algorithm>
#include <cmath>
#include <set>
#include <sstream>
#include <limits>

// 各構造体とJSONの相互変換に使用する項目を定義する
namespace DirectX
{
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(XMFLOAT2, x, y)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(XMFLOAT3, x, y, z)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(XMFLOAT4, x, y, z, w)
} 

// JSON変換用のマクロを使用して、構造体のメンバを列挙する
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(WeaponStats,
                                   damage,
                                   fireInterval,
                                   bulletSpeed,
                                   bulletLifeTime,
                                   bulletRadius,
                                   muzzleDistance,
                                   muzzleHeight,
                                   magazineSize,
                                   reloadTime,
                                   reserveAmmo)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ShotRequest, pos, dir, speed, lifeTime, radius, damage)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(BossActionTiming, windUpSeconds, activeSeconds, recoverySeconds)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    SlimeFanAttackData, timing, count, stepAngleDegrees, speed, lifeTime, radius, damage)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Room, x, y, width, height)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(QuestRunRecord, questIDs, kills, reachedFloor, survived)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SuspendInventory, materials, consumables)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    SuspendWeapon, id, stats, loadedAmmo, reserveAmmo, infiniteReserveAmmo, reloadTimer)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SuspendHealth, maximum, current)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SuspendEnemy,
                                   type,
                                   position,
                                   color,
                                   health,
                                   attackTimer,
                                   noticed,
                                   aiming,
                                   aimTimer,
                                   cooldown,
                                   state,
                                   stateTimer,
                                   firstWait,
                                   dashDirection,
                                   timing,
                                   attack,
                                   shots)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SuspendDrop, id, position, age, kind, item, weapon)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SuspendBullet, position, previous, velocity, life, radius, damage)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SuspendData,
                                   version,
                                   session,
                                   floor,
                                   area,
                                   normalKills,
                                   seed,
                                   inventory,
                                   quests,
                                   position,
                                   rotation,
                                   scale,
                                   health,
                                   weapon,
                                   baseWeapon,
                                   aimYaw,
                                   fireTimer,
                                   invincibleTimer,
                                   elapsed,
                                   playerShots,
                                   enemyShots,
                                   width,
                                   height,
                                   startX,
                                   startY,
                                   stairsX,
                                   stairsY,
                                   tiles,
                                   rooms,
                                   gateActive,
                                   gateX,
                                   gateY,
                                   bossX,
                                   bossY,
                                   stairsUnlocked,
                                   bossSpawned,
                                   bossIndex,
                                   dropRandom,
                                   enemies,
                                   drops,
                                   pendingDrops,
                                   nextDropID,
                                   playerBullets,
                                   enemyBullets,
                                   aimOffset,
                                   aimTarget,
                                   aimDevice,
                                   aimValid)

namespace
{
    // 条件に合わない中断データは読み込みを中止する
    void Check(bool condition)
    {
        if (!condition)
        {
            throw std::runtime_error("Invalid suspend data.");
        }
    }

    void Number(float value, float minimum = -1000000, float maximum = 1000000)
    {
        Check(std::isfinite(value) && value >= minimum && value <= maximum);
    }

    void Vector(const DirectX::XMFLOAT2& p)
    {
        Number(p.x);
        Number(p.y);
    }

    void Vector(const DirectX::XMFLOAT3& p)
    {
        Number(p.x);
        Number(p.y);
        Number(p.z);
    }

    void Color(const DirectX::XMFLOAT4& p)
    {
        Number(p.x, 0, 1);
        Number(p.y, 0, 1);
        Number(p.z, 0, 1);
        Number(p.w, 0, 1);
    }

    void HealthValue(const SuspendHealth& h)
    {
        Number(h.maximum, 0.001f);
        Number(h.current, 0, h.maximum);
    }

    // 武器性能・装填数・予備弾数・リロード状態を検証する
    void Weapon(const SuspendWeapon& w)
    {
        Check(FindWeaponData(static_cast<WeaponID>(w.id)) != nullptr);
        const auto& s = w.stats;
        Number(s.damage, 0.001f);
        Number(s.fireInterval, 0.001f);
        Number(s.bulletSpeed, 0.001f);
        Number(s.bulletLifeTime, 0.001f);
        Number(s.bulletRadius, 0.001f);
        Number(s.muzzleDistance, 0);
        Number(s.muzzleHeight);

        // 武器性能と残弾数が有効な範囲に収まっているか確認する
        Check(s.magazineSize > 0);
        Check(s.reserveAmmo >= 0);
        Number(s.reloadTime, 0.001f);
        Check(w.loadedAmmo >= 0 && w.loadedAmmo <= s.magazineSize);
        Check(w.reserveAmmo >= 0);
        Number(w.reloadTimer, 0.0f, s.reloadTime);

        // リロード中は空き容量があり、補充できる予備弾も必要となる
        if (w.reloadTimer > 0.0f)
        {
            Check(w.loadedAmmo < s.magazineSize);
            Check(w.infiniteReserveAmmo || w.reserveAmmo > 0);
        }
    }

    void Timing(const BossActionTiming& t)
    {
        Number(t.windUpSeconds, 0);
        Number(t.activeSeconds, 0);
        Number(t.recoverySeconds, 0);
    }

    void Shots(const std::vector<ShotRequest>& shots)
    {
        Check(shots.size() <= 10000);
        for (const auto& s : shots)
        {
            Vector(s.pos);
            Vector(s.dir);
            Number(s.speed, 0);
            Number(s.lifeTime, 0);
            Number(s.radius, 0);
            Number(s.damage, 0);
        }
    }

    void Bullets(const std::vector<SuspendBullet>& bullets)
    {
        Check(bullets.size() <= 10000);
        for (const auto& b : bullets)
        {
            Vector(b.position);
            Vector(b.previous);
            Vector(b.velocity);
            Number(b.life);
            Number(b.radius, 0);
            Number(b.damage, 0);
        }
    }

    // ドロップの種類に応じてアイテムの内容を検証する
    void Drop(const SuspendDrop& d)
    {
        Vector(d.position);
        Number(d.age, 0);
        Check(d.kind >= 0 && d.kind <= 2);
        if (d.kind == 0)
        {
            Check(d.item >= 0 && d.item < static_cast<int>(MaterialID::Count));
        }
        else if (d.kind == 1)
        {
            Check(FindConsumableData(static_cast<ConsumableID>(d.item)) != nullptr);
        }
        else
        {
            Weapon(d.weapon);
        }
    }

    // 中断データ全体の整合性を検証する
    void Validate(const SuspendData& d)
    {
        Check(d.version == SUSPEND_DATA_VERSION && d.floor >= 1 && d.floor <= RunState::MAX_FLOOR &&
              d.area >= 0 && d.area <= 2 && d.normalKills >= 0);
        Check(d.width >= 3 && d.width <= 512 && d.height >= 3 && d.height <= 512);
        Check(d.tiles.size() == static_cast<std::size_t>(d.width * d.height));
        for (int tile : d.tiles)
        {
            Check(tile == 0 || tile == 1);
        }
        auto floor = [&](int x, int y)
        {
            return x >= 0 && y >= 0 && x < d.width && y < d.height &&
                   d.tiles[y * d.width + x] == static_cast<int>(TileType::Floor);
        };
        Check(floor(d.startX, d.startY) && floor(d.stairsX, d.stairsY));
        if (d.gateActive)
        {
            Check(floor(d.gateX, d.gateY));
        }
        Vector(d.position);
        Check(floor(static_cast<int>(std::floor(d.position.x + 0.5f)),
                    static_cast<int>(std::floor(d.position.z + 0.5f))));
        Vector(d.rotation);
        Vector(d.scale);
        HealthValue(d.health);
        Check(d.health.current > 0);
        Weapon(d.weapon);
        // 初期武器は予備弾無限の装備として復元する
        Weapon(d.baseWeapon);
        Check(d.baseWeapon.infiniteReserveAmmo);
        Number(d.aimYaw);
        Number(d.fireTimer);
        Number(d.invincibleTimer);
        Number(d.elapsed, 0);
        Vector(d.aimOffset);
        Vector(d.aimTarget);
        Check(d.aimDevice >= 0 && d.aimDevice <= 1);
        Check(d.inventory.materials.size() == static_cast<std::size_t>(MaterialID::Count));
        Check(d.inventory.consumables.size() == static_cast<std::size_t>(ConsumableID::Count));
        Inventory inventory;
        for (std::size_t i = 0; i < d.inventory.materials.size(); ++i)
        {
            int n = d.inventory.materials[i];
            Check(n >= 0 && n <= inventory.GetCapacity());
            if (n)
            {
                Check(inventory.AddMaterial(static_cast<MaterialID>(i), n));
            }
        }
        for (std::size_t i = 0; i < d.inventory.consumables.size(); ++i)
        {
            int n = d.inventory.consumables[i];
            Check(n >= 0 && n <= inventory.GetCapacity());
            if (n)
            {
                Check(inventory.AddConsumable(static_cast<ConsumableID>(i), n));
            }
        }
        Check(d.rooms.size() <= 10000);
        for (const auto& r : d.rooms)
        {
            Check(r.x >= 0 && r.y >= 0 && r.width > 0 && r.height > 0 && r.width <= d.width &&
                  r.height <= d.height && r.x <= d.width - r.width && r.y <= d.height - r.height);
        }
        Check(d.enemies.size() <= 5000 && d.drops.size() <= 10000 && d.pendingDrops.size() <= 10000);
        Check(d.bossIndex >= -1 && d.bossIndex < static_cast<int>(d.enemies.size()));
        if (d.bossIndex >= 0)
        {
            Check(d.bossSpawned && d.enemies[d.bossIndex].type == static_cast<int>(EnemyType::Boss));
        }
        for (const auto& e : d.enemies)
        {
            Check(e.type >= 0 && e.type < static_cast<int>(EnemyType::Count));
            Vector(e.position);
            Color(e.color);
            HealthValue(e.health);
            Number(e.attackTimer);
            Number(e.aimTimer);
            Number(e.cooldown);
            Number(e.stateTimer);
            Number(e.firstWait);
            Vector(e.dashDirection);
            Timing(e.timing);
            Shots(e.shots);
            Check(e.state >= 0 && e.state <= 4);
            if (e.type == static_cast<int>(EnemyType::Boss))
            {
                Timing(e.attack.timing);
                Check(e.attack.count >= 0 && e.attack.count <= 1000);
                Number(e.attack.stepAngleDegrees);
                Number(e.attack.speed, 0);
                Number(e.attack.lifeTime, 0);
                Number(e.attack.radius, 0);
                Number(e.attack.damage, 0);
            }
        }
        std::set<DropID> ids;
        DropID maxID = 0;
        for (const auto& item : d.drops)
        {
            Drop(item);
            Check(item.id > 0 && ids.insert(item.id).second);
            maxID = (std::max)(maxID, item.id);
        }
        for (const auto& item : d.pendingDrops)
        {
            Drop(item);
        }
        Check(d.nextDropID > maxID && d.nextDropID < (std::numeric_limits<DropID>::max)());
        std::mt19937 random;
        std::istringstream rng(d.dropRandom);
        Check(static_cast<bool>(rng >> random));
        Shots(d.playerShots);
        Shots(d.enemyShots);
        Bullets(d.playerBullets);
        Bullets(d.enemyBullets);
        GameSession session;
        session.Reset();
        std::string error;
        Check(SaveSystem::Deserialize(session, d.session, error));
        const auto& active = session.GetQuestBook().GetActiveQuestIDs();
        std::set<QuestInstanceID> questIDs;
        for (auto id : d.quests.questIDs)
        {
            Check(questIDs.insert(id).second && std::find(active.begin(), active.end(), id) != active.end());
        }
        for (int count : d.quests.kills)
        {
            Check(count >= 0);
        }
    }
} // namespace

// 検証に成功したデータだけをJSONに変換する
std::string EncodeSuspendData(const SuspendData& data)
{
    Validate(data);
    return nlohmann::json(data).dump(2);
}

// JSONの形式と内容を検証した後に読み込み結果を反映する
bool DecodeSuspendData(const std::string& text, SuspendData& data, std::string& error)
{
    error.clear();
    try
    {
        Check(text.size() <= 32 * 1024 * 1024);
        const auto json = nlohmann::json::parse(text);
        if (json.at("version").get<int>() != SUSPEND_DATA_VERSION)
        {
            throw std::runtime_error("Unsupported suspend data version.");
        }
        auto candidate = json.get<SuspendData>();
        Validate(candidate);
        data = std::move(candidate);
        return true;
    }
    catch (const std::exception& e)
    {
        error = e.what();
        return false;
    }
}
