#include "FloorItemGenerator.h"
#include "DungeonMap.h"
#include "FloorRule.h"

#include <iterator>
#include <algorithm>
#include <random>
#include <utility>

namespace
{
    struct TilePosition
    {
        int x;
        int y;
    };

    // スタート地点の近くには配置しない
    constexpr int START_EXCLUSION_RADIUS = 3;

    // 階段の周囲にも配置しない
    constexpr int STAIRS_EXCLUSION_RADIUS = 1;

    // 武器用の生成テーブル
    constexpr WeaponID WEAPON_TABLE[] = {
        WeaponID::ShotGun,
        WeaponID::RapidGun,
    };

    // 消耗品用の生成テーブル
    constexpr ConsumableID CONSUMABLE_TABLE[] = {
        ConsumableID::HealingPotion,
    };

    bool IsNear(
        int x,
        int y,
        int targetX,
        int targetY,
        int radius)
    {
        const int dx = x - targetX;
        const int dy = y - targetY;

        return dx * dx + dy * dy
            <= radius * radius;
    }
}

bool FloorItemGenerator::Generate(
    const DungeonMap& map,
    const FloorRule& rule,
    unsigned int seed,
    const std::vector<DirectX::XMFLOAT3>& blockedPositions,
    std::vector<DropRequest>& output)
{
    output.clear();

    if (rule.weaponCountMin < 0 ||
        rule.weaponCountMax < rule.weaponCountMin ||
        rule.consumableCount < 0)
    {
        return false;
    }

    std::vector<TilePosition> candidates;

    for (int y = 0; y < map.GetHeight(); ++y)
    {
        for (int x = 0; x < map.GetWidth(); ++x)
        {
			// 床でない場所は候補にしない
            if (!map.IsFloor(x, y))
            {
                continue;
            }

            // 通路に配置しない
            if (!map.IsRoom(x, y))
            {
                continue;
			}

            if (IsNear(
                x, y,
                map.startX, map.startY,
                START_EXCLUSION_RADIUS))
            {
                continue;
            }

            if (IsNear(
                x, y,
                map.stairsX, map.stairsY,
                STAIRS_EXCLUSION_RADIUS))
            {
                continue;
            }

            bool blocked = false;

            for (const auto& position : blockedPositions)
            {
                int blockedX, blockedY;

                DungeonMap::WorldToTile(
                    position, blockedX, blockedY);

                if (IsNear(
                    x, y,
                    blockedX, blockedY,
                    1))
                {
                    blocked = true;
                    break;
                }
            }

            if (!blocked)
            {
                candidates.push_back({ x, y });
            }
        }
    }

    // 配置位置・武器・消耗品で乱数列を分ける
    std::mt19937 placementRandom(seed ^ 0xA53C9E17u);
    std::mt19937 weaponRandom(seed ^ 0x741B26D3u);
    std::mt19937 consumableRandom(seed ^ 0xC61A952Fu);

    std::shuffle(
        candidates.begin(),
        candidates.end(),
        placementRandom);

    std::uniform_int_distribution<int> weaponCountDraw(
        rule.weaponCountMin,
        rule.weaponCountMax);

    const int weaponCount =
        weaponCountDraw(weaponRandom);

    const std::size_t totalCount =
        static_cast<std::size_t>(weaponCount)
        + static_cast<std::size_t>(rule.consumableCount);

    // 指定個数を置けない場合は、黙って個数を減らさない
    if (candidates.size() < totalCount)
    {
        return false;
    }

    std::uniform_int_distribution<std::size_t>
        weaponTypeDraw(
            0,
            std::size(WEAPON_TABLE) - 1);

    std::uniform_int_distribution<std::size_t>
        consumableTypeDraw(
            0,
            std::size(CONSUMABLE_TABLE) - 1);

    std::vector<DropRequest> requests;
    requests.reserve(totalCount);

    std::size_t nextPosition = 0;

    // 武器を生成する
    for (int i = 0; i < weaponCount; ++i)
    {
        const WeaponID id =
            WEAPON_TABLE[weaponTypeDraw(weaponRandom)];

        WeaponInstance weapon;

        if (!weapon.InitRandom(id, weaponRandom))
        {
            return false;
        }

        const auto& tile =
            candidates[nextPosition++];

        requests.push_back({
            DungeonMap::TileToWorld(tile.x, tile.y),
            InventoryItem{ weapon }
            });
    }

    // 消耗品を生成する
    for (int i = 0; i < rule.consumableCount; ++i)
    {
        const ConsumableID id =
            CONSUMABLE_TABLE[
                consumableTypeDraw(consumableRandom)];

        if (!FindConsumableData(id))
        {
            return false;
        }

        const auto& tile =
            candidates[nextPosition++];

        requests.push_back({
            DungeonMap::TileToWorld(tile.x, tile.y),
            InventoryItem{ id }
            });
    }

    output = std::move(requests);
    return true;
}