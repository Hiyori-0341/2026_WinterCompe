#include "BossSlime.h"
#include "EnemyPathing.h"
#include <cmath>

namespace
{
    const DirectX::XMFLOAT4 BASE_COLOR{ 0.2f, 0.85f, 0.35f, 1.0f };
    const DirectX::XMFLOAT4 WINDUP_COLOR{ 1.0f, 0.9f, 0.2f, 1.0f };
    const DirectX::XMFLOAT4 ACTIVE_COLOR{ 1.0f, 0.4f, 0.2f, 1.0f };
    const DirectX::XMFLOAT4 RECOVERY_COLOR{ 0.3f, 0.7f, 1.0f, 1.0f };
}

BossSlime::BossSlime(const DirectX::XMFLOAT3& pos)
	: BossEnemy(pos, 
        GetEnemyData(EnemyType::Boss),
        GetBossSlimeData().firstWaitSeconds)
{
	m_color = BASE_COLOR;

	m_pos.y = m_radius; // 地面に接するように調整
}

EnemyType BossSlime::GetType() const
{
    return EnemyType::Boss;
}

BossActionTiming BossSlime::SelectNextAction(const EnemyContext& ctx)
{
	const auto& data = GetBossSlimeData();
	m_action = Action::FanShot;

	// 体力割合で攻撃パターンを切り替える
    m_attack = (m_health.GetRatio() <= data.poweredHealthRatio)
        ? data.poweredAttack
		: data.normalAttack;

	return m_attack.timing;
}

void BossSlime::OnActionStart(const EnemyContext& ctx)
{
    switch (m_action)
    {
    case Action::FanShot:
        FireFanShot(ctx);
        break;
    };
}

void BossSlime::OnActionUpdate(const EnemyContext& ctx)
{
    // プレイヤーとの距離
    const float dx = ctx.playerPos.x - m_pos.x;
    const float dz = ctx.playerPos.z - m_pos.z;

    const float distance = std::sqrt(dx * dx + dz * dz);

    // プレイヤーに接近しすぎないようにする
    const float stopDistance = m_radius + 0.4f;

    if (distance <= stopDistance)
    {
        return;
    }

    // 移動先を取得
    const auto target = EnemyPathing::NextWaypoint(
        ctx.map,
        ctx.distanceField,
        m_pos,
        ctx.playerPos,
        m_radius);

    const float toX = target.x - m_pos.x;
    const float toZ = target.z - m_pos.z;

    const float toDistance =
        std::sqrt(toX * toX + toZ * toZ);

    if (toDistance < 0.0001f)
    {
        return;
    }

    // ボスの移動速度を取得
    const float moveSpeed =
        GetEnemyData(EnemyType::Boss).moveSpeed;

    // 移動距離を計算
    const float step = std::fmin(
        moveSpeed * ctx.deltaTime,
        std::fmin(toDistance, distance - stopDistance));

    // 座標を更新
    m_pos.x += toX / toDistance * step;
    m_pos.z += toZ / toDistance * step;
}

void BossSlime::OnActionEnd()
{
}

void BossSlime::OnStageChanged(BossStage previous, BossStage next, const EnemyContext&)
{
    switch (next)
    {
    case BossStage::WindUp:
        m_color = WINDUP_COLOR;
        break;
    case BossStage::Active:
        m_color = ACTIVE_COLOR;
        break;
    case BossStage::Recovery:
        m_color = RECOVERY_COLOR;
        break;
    default:
        m_color = BASE_COLOR;
        break;
    }
}

void BossSlime::FireFanShot(const EnemyContext& ctx)
{
    const float dx = ctx.playerPos.x - m_pos.x;
    const float dz = ctx.playerPos.z - m_pos.z;
    const float length = std::sqrt(dx * dx + dz * dz);

    // 弾数が0以下なら攻撃しない
    if (m_attack.count <= 0)
    {
        return;
    }

    // プレイヤーと座標が一致している場合は
    // Z軸正方向を基準とする
    const float aimX =
        (length >= 0.0001f) ? dx / length : 0.0f;

    const float aimZ =
        (length >= 0.0001f) ? dz / length : 1.0f;

    const float muzzle = m_radius + m_attack.radius;

    for (int i = 0; i < m_attack.count; ++i)
    {
        const float degrees =
            (i - (m_attack.count - 1) * 0.5f) * m_attack.stepAngleDegrees;
        const float angle = DirectX::XMConvertToRadians(degrees);
        const float c = std::cos(angle);
        const float s = std::sin(angle);

        const DirectX::XMFLOAT3 dir{
            aimX * c - aimZ * s,
            0.0f,
            aimX * s + aimZ * c
        };

        ShotRequest shot{};
        shot.pos = {
            m_pos.x + dir.x * muzzle,
            m_pos.y,
            m_pos.z + dir.z * muzzle
        };
        shot.dir = dir;
        shot.speed = m_attack.speed;
        shot.lifeTime = m_attack.lifeTime;
        shot.radius = m_attack.radius;
		shot.damage = m_attack.damage;
        RequestShot(shot);
    }
}
