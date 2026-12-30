#pragma once

#include <vector>
#include "DropItem.h"

class DungeonMap;
struct FloorRule;

class FloorItemGenerator
{
public:
    static bool Generate(
        const DungeonMap& map,
        const FloorRule& rule,
        unsigned int seed,
        const std::vector<DirectX::XMFLOAT3>& blockedPositions,
        std::vector<DropRequest>& output);
};