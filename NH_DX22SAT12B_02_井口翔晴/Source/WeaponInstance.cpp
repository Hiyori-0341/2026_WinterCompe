#include "WeaponInstance.h"
#include <cmath>

bool WeaponInstance::Init(WeaponID id)
{
    const auto* data = FindWeaponData(id);

    if (!data)
    {
        return false;
    }

    m_id = id;
    m_stats = data->stats;

    return true;
}

bool WeaponInstance::InitRandom(
    WeaponID id,
    std::mt19937& random)
{
    if (!Init(id))
    {
        return false;
    }

    const auto* data = FindWeaponData(id);

    if (!data->randomizeStats)
    {
        return true;
    }

    // Še«”\‚ğŠî€’l‚Ì80`120%‚Å’Š‘I‚·‚é
    std::uniform_real_distribution<float>
        multiplier(0.8f, 1.2f);

    m_stats.damage *= multiplier(random);

    // ˜AË‘¬“x‚ªãU‚ê‚µ‚½ê‡‚ÍA
    // ”­ËŠÔŠu‚ª’Z‚­‚È‚é‚æ‚¤‚É‚·‚é
    m_stats.fireInterval /= multiplier(random);

    m_stats.bulletSpeed *= multiplier(random);

    return true;
}


bool WeaponInstance::IsValid() const
{
    return m_id != WeaponID::Count;
}

WeaponID WeaponInstance::GetID() const
{
    return m_id;
}

const WeaponStats& WeaponInstance::GetStats() const
{
    return m_stats;
}

bool WeaponInstance::CreateShots(
    const DirectX::XMFLOAT3& position,
    const DirectX::XMFLOAT3& forward,
    std::vector<ShotRequest>& output) const
{
    const auto* data = FindWeaponData(m_id);

    if (!data || data->projectileCount <= 0)
    {
        return false;
    }

    // ’n–Êã‚Ì”­Ë•ûŒü‚ğ³‹K‰»‚·‚é
    const float length = std::sqrt(
        forward.x * forward.x +
        forward.z * forward.z);

    if (!std::isfinite(length) || length < 0.0001f)
    {
        return false;
    }

    const float directionX = forward.x / length;
    const float directionZ = forward.z / length;

    const float baseAngle =
        std::atan2(directionX, directionZ);

    const float spreadRadians =
        DirectX::XMConvertToRadians(
            data->spreadDegrees);

    // ‚·‚×‚Ä‚Ì’e‚ğ“¯‚¶eŒû‚©‚ç”­Ë‚·‚é
    const DirectX::XMFLOAT3 muzzle{
        position.x
            + directionX * m_stats.muzzleDistance,
        position.y
            + m_stats.muzzleHeight,
        position.z
            + directionZ * m_stats.muzzleDistance
    };

    for (int i = 0; i < data->projectileCount; ++i)
    {
        float offsetAngle = 0.0f;

        if (data->projectileCount > 1)
        {
            const float ratio =
                static_cast<float>(i) /
                static_cast<float>(
                    data->projectileCount - 1);

            offsetAngle =
                (ratio - 0.5f) * spreadRadians;
        }

        const float angle =
            baseAngle + offsetAngle;

        ShotRequest shot{};

        shot.pos = muzzle;

        shot.dir = {
            std::sin(angle),
            0.0f,
            std::cos(angle)
        };

        shot.damage = m_stats.damage;
        shot.speed = m_stats.bulletSpeed;
        shot.lifeTime = m_stats.bulletLifeTime;
        shot.radius = m_stats.bulletRadius;

        output.push_back(shot);
    }

    return true;
}