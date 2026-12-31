#include "EnemyChaser.h"
#include "EnemyPathing.h"
#include <cmath>

EnemyChaser::EnemyChaser(const DirectX::XMFLOAT3& pos)
	: Enemy(pos, GetEnemyData(EnemyType::Chaser))
	, m_moveSpeed(GetEnemyData(EnemyType::Chaser).moveSpeed)
	, m_noticeSteps(GetEnemyData(EnemyType::Chaser).noticeSteps)
	, m_noticed(false)
{
}

EnemyType EnemyChaser::GetType() const
{
	return EnemyType::Chaser;
}



void EnemyChaser::UpdateAI(const EnemyContext& ctx)
{
	// 気づく: プレイヤーまで、歩いて m_noticeSteps 歩以内
	// (直線距離ではないので、壁の向こうにいる敵は、近くても気づかない)
	const int steps = EnemyPathing::GetSteps(ctx.map, ctx.distanceField, m_pos);
	if (!m_noticed && steps >= 0 && steps <= m_noticeSteps)	m_noticed = true;

	if (!m_noticed)	return;

	// プレイヤーの目の前では止まる(重なって震えないように)
	const float distanceX = ctx.playerPos.x - m_pos.x;
	const float distanceZ = ctx.playerPos.z - m_pos.z;
	const float distance = std::sqrt(distanceX * distanceX + distanceZ * distanceZ);
	if (distance < m_radius + 0.4f)	return;

	// 次に向かう地点(直進できればプレイヤー、できなければ、歩数が減る隣のタイル)
	const DirectX::XMFLOAT3 target =
		EnemyPathing::NextWaypoint(ctx.map, ctx.distanceField, m_pos, ctx.playerPos, m_radius);

	const float toX = target.x - m_pos.x;
	const float toZ = target.z - m_pos.z;
	const float toDistance = std::sqrt(toX * toX + toZ * toZ);
	if (toDistance < 0.0001f)	return;

	// 目標を行き過ぎないよう、「速さ×時間」と「目標までの距離」の小さい方だけ進む
	const float step = std::fmin(m_moveSpeed * ctx.deltaTime, toDistance);
	m_pos.x += toX / toDistance * step;
	m_pos.z += toZ / toDistance * step;
}
