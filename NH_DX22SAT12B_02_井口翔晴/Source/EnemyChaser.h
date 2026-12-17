#pragma once
#include "Enemy.h"

// プレイヤーに気づくと追跡する敵
// 発見する前はその場で動かないが、発見すると追跡される
class EnemyChaser final : public Enemy
{
public:
	explicit EnemyChaser(const DirectX::XMFLOAT3& pos);

protected:
	void UpdateAI(
		float deltaTime,
		const DirectX::XMFLOAT3& playerPos,
		const DungeonMap& map) override;

private:
	float  m_moveSpeed;
	float  m_noticeRadius;
	bool   m_noticed;

};
