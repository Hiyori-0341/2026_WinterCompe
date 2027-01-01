#pragma once
#include "Enemy.h"

// ボスの共通する行動の段階
enum class BossStage
{
	Waiting,
	WindUp,
	Active,
	Recovery,
	Dead
};

struct BossActionTiming
{
	float windUpSeconds   = 0.6f; // 準備時間
	float activeSeconds   = 0.2f; // 攻撃時間
	float recoverySeconds = 1.5f; // 回復時間
};

class BossEnemy : public Enemy
{
    friend class SuspendSystem;
public:
	bool IsBoss() const override final;

	EnemyType GetType() const override = 0;
protected:
	BossEnemy(
		const DirectX::XMFLOAT3& pos,
		const EnemyData& data,
		float firstWaitSeconds
	);

	// 状態進行は基底クラスで統一する
	void UpdateAI(const EnemyContext& ctx) override final;

	// 派生クラスで行動を選び、時間設定を返す
	virtual BossActionTiming SelectNextAction(
		const EnemyContext& ctx) = 0;

	// 攻撃中に入った瞬間に一度だけ呼ぶ
	virtual void OnActionStart(
		const EnemyContext& ctx) = 0;

	// 攻撃中に毎フレーム呼ぶ
	virtual void OnActionUpdate(
		const EnemyContext& ctx) = 0;

	// 攻撃中を抜けるときに一度だけ呼ぶ
	virtual void OnActionEnd() = 0;

	// 予備動作中の更新 必要なボスのみ実装
	virtual void OnWindUpUpdate(const EnemyContext& ctx);

	// 色やアニメーションの変化などに使用する
	virtual void OnStageChanged(
		BossStage,
		BossStage,
		const EnemyContext&);

	BossStage GetStage() const;

	float GetStageTimer() const;

private:
	void BeginNextAction(const EnemyContext& ctx);

	void ChangeStage(
		BossStage newStage,
		const EnemyContext& ctx);

private:
	BossStage m_stage = BossStage::Waiting;

	BossActionTiming m_timing;

	float m_stageTimer = 0.0f;
	float m_firstWaitSeconds = 0.0f;
};