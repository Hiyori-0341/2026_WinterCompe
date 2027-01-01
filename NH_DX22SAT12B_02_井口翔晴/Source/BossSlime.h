#pragma once
#include "BossEnemy.h"
#include "BossSlimeData.h"

class BossSlime final : public BossEnemy
{
    friend class SuspendSystem;
public:
	explicit BossSlime(const DirectX::XMFLOAT3& pos);

	EnemyType GetType() const override final;
protected:
	BossActionTiming SelectNextAction(const EnemyContext& ctx) override final;

	void OnActionStart(const EnemyContext& ctx) override final;
	void OnActionUpdate(const EnemyContext& ctx) override final;
	void OnActionEnd() override final;
	void OnStageChanged(
		BossStage previous,
		BossStage next,
		const EnemyContext&) override final;

private:
	enum class Action
	{
		FanShot
	};

	void FireFanShot(const EnemyContext& ctx);

	Action m_action = Action::FanShot;
	SlimeFanAttackData m_attack{};
};
