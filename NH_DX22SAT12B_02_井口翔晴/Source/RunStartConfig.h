#pragma once

#include <optional>
#include "QuestData.h"
#include "WeaponData.h"
#include "Inventory.h"
#include "RandomQuest.h"

// 新しい探索を開始するときの設定
struct RunStartConfig
{
    std::vector<QuestInstanceID> questIDs;

    WeaponID initialWeapon = WeaponID::StarterGun;

    int initialEmergencyPotionCount = 2;

    // 地上から持ち込む通常アイテム
    // ビルド配布の応急回復薬は含めない
    Inventory initialInventory;

    unsigned int baseSeed = 12345u;
};