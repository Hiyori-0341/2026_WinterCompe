#include "FloorItemGenerator.h"
#include "DungeonMap.h"

#include <algorithm>
#include <random>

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

std::vector<DropRequest>
FloorItemGenerator::Generate(
    const DungeonMap& map,
    int itemCount,
    unsigned int seed)
{
    std::vector<DropRequest> requests;

    if (itemCount <= 0)
    {
        return requests;
    }

    std::vector<TilePosition> candidates;

    for (int y = 0; y < map.GetHeight(); ++y)
    {
        for (int x = 0; x < map.GetWidth(); ++x)
        {
            if (!map.IsFloor(x, y))
            {
                continue;
            }

            if (IsNear(
                x,
                y,
                map.startX,
                map.startY,
                START_EXCLUSION_RADIUS))
            {
                continue;
            }

            if (IsNear(
                x,
                y,
                map.stairsX,
                map.stairsY,
                STAIRS_EXCLUSION_RADIUS))
            {
                continue;
            }

            candidates.push_back({ x, y });
        }
    }

    // マップ生成や敵配置とは別の乱数列にする
    std::mt19937 random(seed ^ 0xA53C9E17u);

    std::shuffle(
        candidates.begin(),
        candidates.end(),
        random);

    const std::size_t spawnCount = std::min(
        candidates.size(),
        static_cast<std::size_t>(itemCount));

    requests.reserve(spawnCount);

    for (std::size_t i = 0; i < spawnCount; ++i)
    {
        const auto& tile = candidates[i];

        // アイテムを増やしたらここを拡張して、ランダムにする
        requests.push_back({
            DungeonMap::TileToWorld(tile.x, tile.y),
            InventoryItem{ ConsumableID::HealingPotion }
            });
    }

    return requests;
}