#pragma once
#include "Enemy.h"

// プレイヤーに気づくと追跡する敵
// 発見する前はその場で動かないが、発見すると追跡される
class EnemyChaser final : public Enemy
{
    friend class SuspendSystem;
public:
	explicit EnemyChaser(const DirectX::XMFLOAT3& pos);
	
	EnemyType GetType() const override;
protected:
	void UpdateAI(const EnemyContext& ctx) override;

private:
	float  m_moveSpeed;
	int  m_noticeSteps;
	bool   m_noticed;

};
