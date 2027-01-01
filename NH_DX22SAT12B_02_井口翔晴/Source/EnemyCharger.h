#pragma once
#include "Enemy.h"

// —\”õ“®ìŒã‚É‚Ü‚Á‚·‚®“Ëi‚·‚é“G
class EnemyCharger final : public Enemy
{
    friend class SuspendSystem;
public:
	explicit EnemyCharger(const DirectX::XMFLOAT3& pos);

	EnemyType GetType() const override;

protected:
	void UpdateAI(const EnemyContext& ctx) override;

private:
	enum class State
	{
		Idle,
		Approaching,
		Windup,
		Dash,
		Rest
	};

	void ChangeState(State next);
	void UpdateApproaching(const EnemyContext& ctx);
	void UpdateWindup(const EnemyContext& ctx);
	void UpdateDash(const EnemyContext& ctx);
	void UpdateRest(const EnemyContext& ctx);

private:
	State m_state;
	float m_stateTimer;
	float m_moveSpeed;
	int m_noticeSteps;
	DirectX::XMFLOAT2 m_dashDir;	///< “Ëi‚ÌŒü‚«(XZ•½–Ê)
};