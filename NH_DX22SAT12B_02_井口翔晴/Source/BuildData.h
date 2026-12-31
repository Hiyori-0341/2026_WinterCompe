#pragma once

#include <optional>
#include "RunStartConfig.h"

enum class BuildID
{
    Standard,
    Spread,
    Rapid,
    Count,
};

struct BuildData
{
    const char* name;
    const char* description;

    WeaponID initialWeapon;
    int emergencyPotionCount;
};

const BuildData* FindBuildData(BuildID id);

std::optional<RunStartConfig> MakeRunStartConfig(
    BuildID id,
    unsigned int seed);