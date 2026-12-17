#include "EnemyChaser.h"
#include <cmath>

EnemyChaser::EnemyChaser(const DirectX::XMFLOAT3& pos)
	:  Enemy(pos, 0.4f, 3.0f)
	, m_noticeRadius(7.0f)
	, m_noticed(false)
	, m_moveSpeed(2.5f)
{ }

void EnemyChaser::UpdateAI(
	float deltaTime, 
	const DirectX::XMFLOAT3& playerPos, 
	const DungeonMap& map)
{
	// プレイヤーまでの差を求めて
	// 距離を求める
	float distanceX = playerPos.x - m_pos.x;
	float distanceZ = playerPos.z - m_pos.z;
	
	float distance = 
		std::sqrt(
			(distanceX * distanceX) + 
			(distanceZ * distanceZ));

	// 未発見で、プレイヤーとの距離が発覚距離に入っていればtrueにする
	if (!m_noticed && distance < m_noticeRadius)	m_noticed = true;
	
	// 気づいていなければ何もしない
	if (!m_noticed)	return;

	//プレイヤーに向かって移動する

	// distanceがほぼ0の時に、0で割らないようにする
	if (distance < 0.0001f)	return;

	float moveDistanceX = distanceX / distance;
	float moveDistanceZ = distanceZ / distance;

	// m_moveSpeedをdeltaTimeに掛けてそれぞれに掛ける
	moveDistanceX *= m_moveSpeed * deltaTime;
	moveDistanceZ *= m_moveSpeed * deltaTime;

	//プレイヤーに重なった状態で震えないようにする
	if (distance < (m_radius + 0.4f))
		return;

	// m_posに追加する
	m_pos.x += moveDistanceX;
	m_pos.z += moveDistanceZ;
}
