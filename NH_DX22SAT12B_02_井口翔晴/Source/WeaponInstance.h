#pragma once

#include <random>
#include <vector>

#include "WeaponData.h"
#include "ShotRequest.h"

class WeaponInstance
{
    friend class SuspendSystem;
public:
    // Šî€’l‚»‚Ì‚Ü‚Ü‚Å¶¬‚·‚é
    bool Init(WeaponID id);

    // •Ší‚Ìİ’è‚É]‚Á‚ÄŒÂ‘Ì·‚ğ•t‚¯‚é
    bool InitRandom(
        WeaponID id,
        std::mt19937& random);

    bool IsValid() const;
    WeaponID GetID() const;

    const WeaponStats& GetStats() const;

    // ”­ËˆË—Š‚ğo—Íæ‚Ö’Ç‰Á‚·‚é
    bool CreateShots(
        const DirectX::XMFLOAT3& position,
        const DirectX::XMFLOAT3& forward,
        std::vector<ShotRequest>& output) const;

private:
    WeaponID m_id = WeaponID::Count;
    WeaponStats m_stats{};
};