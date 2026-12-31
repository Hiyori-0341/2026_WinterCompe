#pragma once

#include <optional>
#include "QuestData.h"
#include "WeaponData.h"

// V‚µ‚¢’Tõ‚ğŠJn‚·‚é‚Æ‚«‚Ìİ’è
struct RunStartConfig
{
    std::optional<QuestID> quest;

    WeaponID initialWeapon = WeaponID::StarterGun;

    int initialEmergencyPotionCount = 2;

    unsigned int baseSeed = 12345u;
};