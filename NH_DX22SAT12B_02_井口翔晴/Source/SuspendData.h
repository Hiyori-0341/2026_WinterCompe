#pragma once
#include <string>
#include <vector>
#include <array>
#include "RandomQuest.h"
#include "WeaponData.h"
#include "ShotRequest.h"
#include "BossSlimeData.h"
#include "DungeonMap.h"
#include "DropItem.h"

// 中断データの保存形式のバージョン
inline constexpr int SUSPEND_DATA_VERSION = 2;

struct SuspendInventory
{
    std::vector<int> materials, consumables;
};

// 武器の基本性能とプレイ中に変動する状態
struct SuspendWeapon
{
    int id = 0;
    WeaponStats stats;
    int loadedAmmo = 0;             // 現在の装填数
    int reserveAmmo = 0;            // 現在の予備弾数
    bool infiniteReserveAmmo = false; // 予備弾が無限か
    float reloadTimer = 0.0f;       // リロード完了までの残り時間（秒）
};

struct SuspendHealth
{
    float maximum = 1, current = 1;
};

struct SuspendEnemy
{
    int type = 0;
    DirectX::XMFLOAT3 position{};
    DirectX::XMFLOAT4 color{};
    SuspendHealth health;
    float attackTimer = 0;
    bool noticed = false, aiming = false;
    float aimTimer = 0, cooldown = 0;
    int state = 0;
    float stateTimer = 0, firstWait = 0;
    DirectX::XMFLOAT2 dashDirection{};
    BossActionTiming timing;
    SlimeFanAttackData attack{};
    std::vector<ShotRequest> shots;
};

struct SuspendDrop
{
    DropID id = 0;
    DirectX::XMFLOAT3 position{};
    float age = 0;
    int kind = 0, item = 0;
    SuspendWeapon weapon;
};

struct SuspendBullet
{
    DirectX::XMFLOAT3 position{}, previous{}, velocity{};
    float life = 0, radius = 0, damage = 0;
};

// 中断時点のゲーム内の状態
struct SuspendData
{
    int version = SUSPEND_DATA_VERSION;
    std::string session;
    int floor = 1, area = 0, normalKills = 0;
    unsigned int seed = 0;
    SuspendInventory inventory;
    QuestRunRecord quests;
    DirectX::XMFLOAT3 position{}, rotation{}, scale{1, 1, 1};
    SuspendHealth health;
    SuspendWeapon weapon;
    SuspendWeapon baseWeapon;       // 弾切れ時に戻る初期武器
    float aimYaw = 0, fireTimer = 0, invincibleTimer = 0, elapsed = 0;
    std::vector<ShotRequest> playerShots, enemyShots;
    int width = 0, height = 0, startX = 0, startY = 0, stairsX = 0, stairsY = 0;
    std::vector<int> tiles;
    std::vector<Room> rooms;
    bool gateActive = false;
    int gateX = 0, gateY = 0, bossX = 0, bossY = 0;
    bool stairsUnlocked = false, bossSpawned = false;
    int bossIndex = -1;
    std::string dropRandom;
    std::vector<SuspendEnemy> enemies;
    std::vector<SuspendDrop> drops, pendingDrops;
    DropID nextDropID = 1;
    std::vector<SuspendBullet> playerBullets, enemyBullets;
    DirectX::XMFLOAT2 aimOffset{};
    DirectX::XMFLOAT3 aimTarget{};
    int aimDevice = 0;
    bool aimValid = false;
};

std::string EncodeSuspendData(const SuspendData& data);
bool DecodeSuspendData(const std::string& text, SuspendData& data, std::string& error);
