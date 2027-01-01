#pragma once
#include "Enemy.h"

class EnemyShooter : public Enemy
{
    friend class SuspendSystem;
public:
	explicit EnemyShooter(const DirectX::XMFLOAT3& pos);

	EnemyType GetType() const override;
protected:
	void UpdateAI(const EnemyContext& ctx) override;

private:
	void MoveTowards(const DirectX::XMFLOAT3& target, float deltaTime);
	void MoveAwayFrom(const EnemyContext& ctx, float awayX,float awayZ);
	void Fire(const EnemyContext& ctx);

private:
	float m_moveSpeed;
	int m_noticeSteps;
	bool m_noticed;
	bool m_aiming;
	float m_aimTimer;
	float m_cooldown;
};