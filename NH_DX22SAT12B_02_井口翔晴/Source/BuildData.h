#pragma once

#include <optional>
#include <cstdint>
#include <vector>
#include "Material.h"
#include "RunStartConfig.h"

enum class BuildID
{
    Standard,
    Spread,
    Rapid,
    Count,
};

struct BuildMaterialCost
{
    MaterialID id;
    int count;
};

struct BuildUnlockCondition
{
    bool initiallyUnlocked = false;
    std::int64_t money = 0;
    std::vector<BuildMaterialCost> materials;
};

enum class BuildUnlockResult
{
    Success, InvalidBuild, AlreadyUnlocked, NotEnoughMoney,
    NotEnoughMaterials, InvalidCost, Busy,
};

struct BuildData
{
    const char* name;
    const char* description;

    WeaponID initialWeapon;
    int emergencyPotionCount;
    BuildUnlockCondition unlock;
};

const BuildData* FindBuildData(BuildID id);

std::optional<RunStartConfig> MakeRunStartConfig(
    BuildID id,
    unsigned int seed);