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
    
    // 装填数をMAXにし、予備弾倉を設定
    m_loadedAmmo = m_stats.magazineSize;
    m_reserveAmmo = m_stats.reserveAmmo;


    // 初期銃なら予備弾倉を無限にする
    m_infiniteReserveAmmo = false;

    // リロードタイマーを0にする
    m_reloadTimer = 0.0f;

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

    // 各性能を基準値の80～160%で抽選する
    std::uniform_real_distribution<float>
        multiplier(0.8f, 1.6f);

    m_stats.damage *= multiplier(random);

    // 連射速度が上振れした場合は、
    // 発射間隔が短くなるようにする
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
    std::vector<ShotRequest>& output)
{
    // リロード中は射撃不可
    if (IsReloading())
    {
        return false;
	}

    const auto* data = FindWeaponData(m_id);

	// 武器データが見つからない場合は発射しない
	// 弾数が0以下の場合は発射しない
    if (!data || data->projectileCount <= 0)
    {
        return false;
    }

	// 残り弾数が0以下の場合はリロード処理を挟む
    if (m_loadedAmmo <= 0)
    {
        return false;
	}

    // 地面上の発射方向を正規化する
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

    // すべての弾を同じ銃口から発射する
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

    // 弾薬を減らす
    m_loadedAmmo--;


    return true;
}

bool WeaponInstance::StartReload()
{
	// 無効な武器ならリロードできない
    if (!IsValid()) return false;

	// すでに満タンならリロードできない
	if (m_loadedAmmo >= m_stats.magazineSize) return false;

	// 既にリロード中ならリロードできない
	if (IsReloading()) return false;

	// 予備弾倉が無い場合で、無限じゃない場合はリロードできない
	if (!m_infiniteReserveAmmo && m_reserveAmmo <= 0) return false;

	// リロードタイマーを設定する
	m_reloadTimer = m_stats.reloadTime;

    return true;
}

void WeaponInstance::UpdateReload(float deltaTime)
{
	// リロード中でなければ何もしない
	if (!IsReloading()) return;

    // 残り時間を減らす
	m_reloadTimer -= deltaTime;

	// リロードが完了したら弾を補充する
    if (m_reloadTimer <= 0.0f)
    {
		m_reloadTimer = 0.0f;

        // 補充に必要な弾の計算
		int need = m_stats.magazineSize - m_loadedAmmo;

        // 予備弾が有限の場合
        if (!m_infiniteReserveAmmo)
        {
            // 予備弾が足りない場合は、補充できるだけ補充する
            if (m_reserveAmmo < need)
            {
                need = m_reserveAmmo;
            }
            // 予備弾を減らす
            m_reserveAmmo -= need;
		}

		// 装填数を増やす
		m_loadedAmmo += need;
    }
}

void WeaponInstance::CancelReload()
{
	m_reloadTimer = 0.0f;
}

bool WeaponInstance::IsReloading() const
{
    return m_reloadTimer > 0.0f;
}

void WeaponInstance::SetInfiniteReserve()
{
	m_infiniteReserveAmmo = true;
}

bool WeaponInstance::IsMagazineEmpty() const
{
    return m_loadedAmmo <= 0;
}

bool WeaponInstance::IsOutofAmmo() const
{
    return 
        !m_infiniteReserveAmmo &&
         m_loadedAmmo <= 0 &&
         m_reserveAmmo <= 0;
}

int WeaponInstance::GetLoadedAmmo() const
{
    return m_loadedAmmo;
}

int WeaponInstance::GetReserveAmmo() const
{
    return m_reserveAmmo;
}

bool WeaponInstance::HasInfiniteReserve() const
{
    return m_infiniteReserveAmmo;
}
