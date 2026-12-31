#include "EnemyShooter.h"
#include "EnemyPathing.h"
#include <cmath>
#include <algorithm>

namespace
{
	// 調整用の数値。体力などはEnemyDataのテーブルで決める
	constexpr float KEEP_MIN = 3.0f;		// これより近いと離れる
	constexpr float KEEP_MAX = 6.0f;		// これより遠いと近づく
	constexpr float SHOOT_RANGE = 8.0f;		// これ以内なら撃つ
	constexpr float AIM_TIME = 0.4f;		// 狙ってから撃つまで
	constexpr float SHOT_INTERVAL = 1.8f;	// 撃ってから次に狙うまで
	constexpr float FIRST_DELAY = 1.0f;		// 気づいてから最初に狙うまで

	constexpr float BULLET_SPEED = 6.0f;
	constexpr float BULLET_LIFE = 2.5f;
	constexpr float BULLET_RADIUS = 0.15f;
	constexpr float BULLET_DAMAGE = 3.0f;


	const DirectX::XMFLOAT4 COLOR_BASE = { 0.70f, 0.30f, 1.00f, 1.0f };
	const DirectX::XMFLOAT4 COLOR_AIM = { 1.00f, 0.95f, 0.30f, 1.0f };
}

EnemyShooter::EnemyShooter(const DirectX::XMFLOAT3& pos)
	: Enemy(pos, GetEnemyData(EnemyType::Shooter))
	, m_moveSpeed(GetEnemyData(EnemyType::Shooter).moveSpeed)
	, m_noticeSteps(GetEnemyData(EnemyType::Shooter).noticeSteps)
	, m_noticed(false)
	, m_aiming(false)
	, m_aimTimer(0.0f)
	, m_cooldown(FIRST_DELAY)
{
	m_color = COLOR_BASE;
}

EnemyType EnemyShooter::GetType() const
{
	return EnemyType::Shooter;
}

void EnemyShooter::UpdateAI(const EnemyContext& ctx)
{
	// 敵がプレイヤーに気づいているかどうかを判定する
	const int steps = EnemyPathing::GetSteps(ctx.map,ctx.distanceField,m_pos);
	if (!m_noticed && steps >= 0 && steps <= m_noticeSteps)	m_noticed = true;
	if (!m_noticed)	return;

	m_cooldown = std::max(0.0f, m_cooldown - ctx.deltaTime);

	// 狙っている間は止まって点滅し、時間で発射する
	if (m_aiming)
	{
		m_aimTimer += ctx.deltaTime;
		const bool on = (static_cast<int>(m_aimTimer / 0.1f) % 2) == 0;
		m_color = on ? COLOR_AIM : COLOR_BASE;

		if ( m_aimTimer >= AIM_TIME)
		{
			Fire(ctx);
			m_aiming = false;
			m_cooldown = SHOT_INTERVAL;
			m_color = COLOR_BASE;
		}

		return;
	}

	const float dx = ctx.playerPos.x - m_pos.x;
	const float dz = ctx.playerPos.z - m_pos.z;
	const float distance = std::sqrt(dx * dx + dz * dz);
	const bool clear = EnemyPathing::HasClearPath(ctx.map, m_pos, ctx.playerPos, m_radius);

	// 遠い、または壁越しなら壁を回り込んで近づく
	if (distance > KEEP_MAX || !clear)
	{
		const DirectX::XMFLOAT3 target = 
			EnemyPathing::NextWaypoint(ctx.map, ctx.distanceField, m_pos, ctx.playerPos, m_radius);

		MoveTowards(target, ctx.deltaTime);
		return;
	}

	// 近すぎるなら離れる
	if (distance < KEEP_MIN && distance > 0.0001f)
	{
		MoveAwayFrom(ctx, -dx / distance, -dz / distance);
	}

	// 見通しがよく、射程内で、準備ができていれば狙い始める
	if (m_cooldown <= 0.0f && distance <= SHOOT_RANGE)
	{
		m_aiming = true;
		m_aimTimer = 0.0f;
	}
}

void EnemyShooter::MoveTowards(const DirectX::XMFLOAT3& target, float deltaTime)
{
	const float toX = target.x - m_pos.x;
	const float toZ = target.z - m_pos.z;
	const float toDistance = std::sqrt(toX * toX + toZ * toZ);
	if (toDistance < 0.0001f) return;

	const float step = std::fmin(m_moveSpeed * deltaTime, toDistance);
	m_pos.x += toX / toDistance * step;
	m_pos.z += toZ / toDistance * step;
}

void EnemyShooter::MoveAwayFrom(const EnemyContext& ctx,float awayX,float awayZ)
{
	const float step = m_moveSpeed * ctx.deltaTime;

	// 離れる向き、行き止まりなら横へ
	const float dirs[3][2] = {
		{  awayX,  awayZ },
		{ -awayZ,  awayX },
		{  awayZ, -awayX}
	};

	for (const auto& dir : dirs)
	{
		DirectX::XMFLOAT3 next = m_pos;
		next.x += dir[0] * step;
		next.z += dir[1] * step;
		if (EnemyPathing::HasClearPath(ctx.map, m_pos, next, m_radius))
		{
			m_pos = next;
			return;
		}
	}
}

void EnemyShooter::Fire(const EnemyContext& ctx)
{

	// 撃つ瞬間のプレイヤーの位置へ向ける
	const float dx = ctx.playerPos.x - m_pos.x;
	const float dz = ctx.playerPos.z - m_pos.z;
	const float len = std::sqrt(dx * dx + dz * dz);
	if (len < 0.0001f) return;

	const DirectX::XMFLOAT3 dir( dx / len, 0.0f, dz / len );
	const float muzzle = m_radius + 0.2f;

	ShotRequest shot;
	shot.pos = DirectX::XMFLOAT3(m_pos.x + dir.x * muzzle, m_pos.y, m_pos.z + dir.z * muzzle);
	shot.dir = dir;
	shot.speed = BULLET_SPEED;
	shot.lifeTime = BULLET_LIFE;
	shot.radius = BULLET_RADIUS;
	shot.damage = BULLET_DAMAGE;
	RequestShot(shot);
}

