#include "EnemyCharger.h"
#include "EnemyPathing.h"
#include <cmath>

namespace
{
	// 調整用の数値。体力などはEnemyDataのテーブルで決める
	constexpr float CHARGE_RANGE = 5.0f;	// この距離以内で直進できれば突進に入る
	constexpr float WINDUP_TIME = 0.7f;		// 予備動作の長さ
	constexpr float LOCK_TIME = 0.25f;		// 突進のこの時間前に向きを固定する
	constexpr float DASH_SPEED = 9.0f;		// 突進の速さ(m/秒)
	constexpr float DASH_MAX_TIME = 0.6f;	// 突進の最大時間
	constexpr float REST_TIME = 1.0f;		// 突進後の休止

	const DirectX::XMFLOAT4 COLOR_BASE = { 1.0f, 0.55f, 0.10f, 1.0f };
	const DirectX::XMFLOAT4 COLOR_FLASH = { 1.0f, 1.0f, 0.90f, 1.0f };
	const DirectX::XMFLOAT4 COLOR_DASH = { 1.0f, 0.15f, 0.10f, 1.0f };
	const DirectX::XMFLOAT4 COLOR_REST = { 0.55f, 0.40f, 0.25f, 1.0f };
}

EnemyCharger::EnemyCharger(const DirectX::XMFLOAT3& pos)
	: Enemy(pos, GetEnemyData(EnemyType::Charger))
	, m_state(State::Idle)
	, m_stateTimer(0.0f)
	, m_moveSpeed(GetEnemyData(EnemyType::Charger).moveSpeed)
	, m_noticeSteps(GetEnemyData(EnemyType::Charger).noticeSteps)
	, m_dashDir({ 0.0f, 1.0f })
{
	m_color = COLOR_BASE;
}

EnemyType EnemyCharger::GetType() const
{
	return EnemyType::Charger;
}

void EnemyCharger::ChangeState(State next)
{
	m_state = next;
	m_stateTimer = 0.0f;

	switch (next)
	{
	case State::Dash: 			m_color = COLOR_DASH;	break;
	case State::Rest:			m_color = COLOR_REST;	break;
	default:					m_color = COLOR_BASE;	break;
	};
}

void EnemyCharger::UpdateAI(const EnemyContext& ctx)
{
	switch (m_state)
	{
	case EnemyCharger::State::Idle:
	{
		// 気づく: プレイヤーまで、歩いて m_noticeSteps 歩以内
		const int steps = EnemyPathing::GetSteps(ctx.map, ctx.distanceField, m_pos);
		if (steps >= 0 && steps <= m_noticeSteps)
		{
			// プレイヤーまで直進できるか
			const bool canDash = EnemyPathing::HasClearPath(ctx.map, m_pos, ctx.playerPos, m_radius);
			if (canDash)	ChangeState(State::Approaching);
			break;
		}
		break;
	}
	case EnemyCharger::State::Approaching:	UpdateApproaching(ctx); break;
	case EnemyCharger::State::Windup:		UpdateWindup(ctx);		break;
	case EnemyCharger::State::Dash:			UpdateDash(ctx);		break;
	case EnemyCharger::State::Rest:			UpdateRest(ctx);		break;
	}
}

void EnemyCharger::UpdateApproaching(const EnemyContext& ctx)
{
	const float distanceX = ctx.playerPos.x - m_pos.x;
	const float distanceZ = ctx.playerPos.z - m_pos.z;
	const float distance = std::sqrt(distanceX * distanceX + distanceZ * distanceZ);

	// 近くてまっすぐ進めるなら突進に入る
	if ( distance <= CHARGE_RANGE && 
		EnemyPathing::HasClearPath(ctx.map, m_pos, ctx.playerPos, m_radius))
	{
		ChangeState(State::Windup);
		return;
	}

	// それ以外は壁を回り込んで接近する
	const DirectX::XMFLOAT3 target =
		EnemyPathing::NextWaypoint(ctx.map, ctx.distanceField, m_pos, ctx.playerPos, m_radius);

	const float toX = target.x - m_pos.x;
	const float toZ = target.z - m_pos.z;
	const float toDistance = std::sqrt(toX * toX + toZ * toZ);
	if (toDistance < 0.0001f)	return;

	const float step = std::fmin(m_moveSpeed * ctx.deltaTime, toDistance);
	m_pos.x += toX / toDistance * step;
	m_pos.z += toZ / toDistance * step;
}

void EnemyCharger::UpdateWindup(const EnemyContext& ctx)
{
	m_stateTimer += ctx.deltaTime;

	// 突進の直前までプレイヤーの方を固定で向き続ける
	//　直前に固定する
	if (m_stateTimer >= WINDUP_TIME - LOCK_TIME)
	{
		const float dx = ctx.playerPos.x - m_pos.x;
		const float dz = ctx.playerPos.z - m_pos.z;
		const float len = std::sqrt(dx * dx + dz * dz);

		if (len > 0.0001f)
			m_dashDir = DirectX::XMFLOAT2{ dx / len, dz / len };
	}

	// 0.1秒ごとに点滅する
	const bool on = (static_cast<int>(m_stateTimer / 0.1f) % 2 ) == 0;
	m_color = on ? COLOR_FLASH : COLOR_BASE;

	if (m_stateTimer >= WINDUP_TIME)
	{
		ChangeState(State::Dash);
	}
}

void EnemyCharger::UpdateDash(const EnemyContext& ctx)
{
	m_stateTimer += ctx.deltaTime;

	const float step = DASH_SPEED * ctx.deltaTime;
	DirectX::XMFLOAT3 next = m_pos;
	next.x += m_dashDir.x * step;
	next.z += m_dashDir.y * step;

	// 壁際をかすめて止まらないように、判定の半径を少し小さくする
	if ( !EnemyPathing::HasClearPath(ctx.map, m_pos, next, m_radius * 0.8f))
	{
		ChangeState(State::Rest);
		return;
	}

	m_pos = next;
	if (m_stateTimer >= DASH_MAX_TIME)
	{
		ChangeState(State::Rest);
	}
}

void EnemyCharger::UpdateRest(const EnemyContext& ctx)
{
	m_stateTimer += ctx.deltaTime;
	if (m_stateTimer >= REST_TIME)
	{
		ChangeState(State::Idle);
	}
}
