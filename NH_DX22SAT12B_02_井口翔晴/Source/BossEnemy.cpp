#include "BossEnemy.h"
#include <algorithm>

bool BossEnemy::IsBoss() const
{
    return true;
}

BossEnemy::BossEnemy(
    const DirectX::XMFLOAT3& pos,
    const EnemyData& data, 
    float firstWaitSeconds)
	: Enemy(pos, data)
	, m_firstWaitSeconds(std::max(0.0f,firstWaitSeconds))
{
}

void BossEnemy::UpdateAI(const EnemyContext& ctx)
{
    // 死亡時は攻撃を終了
    // 未処理の発射依頼を削除する
    if (!IsAlive())
    {
        if (m_stage != BossStage::Dead)
        {
            ChangeStage(BossStage::Dead, ctx);
            m_pendingShots.clear();
		}

        return;
	}

    const float dt = std::max(0.0f, ctx.deltaTime);

    switch (m_stage)
    {
    case BossStage::Waiting:
		m_stageTimer += dt;

        if (m_stageTimer >= m_firstWaitSeconds)
        {
            BeginNextAction(ctx);
        }
		break;

    case BossStage::WindUp:
		OnWindUpUpdate(ctx);
        m_stageTimer += dt;

        if (m_stageTimer >= m_timing.windUpSeconds)
        {
            ChangeStage(BossStage::Active, ctx);
		}
        break;

	case BossStage::Active:
    {
        // 突進などの更新が残り時間を超えないようにする
		const float remaining = std::max(
            0.0f,
            m_timing.activeSeconds - m_stageTimer);

		EnemyContext actionCtx = ctx;
		actionCtx.deltaTime = std::min(dt, remaining);

        if (actionCtx.deltaTime > 0.0f)
        {
            OnActionUpdate(actionCtx);
		}

        m_stageTimer += dt;

        if (m_stageTimer >= m_timing.activeSeconds)
        {
			ChangeStage(BossStage::Recovery, ctx);
        }
		break;
    }

    case BossStage::Recovery:
        m_stageTimer += dt;

        if (m_stageTimer >= m_timing.recoverySeconds)
        {
            BeginNextAction(ctx);
        }

		break;

    case BossStage::Dead:
        break;
    }
}

void BossEnemy::OnWindUpUpdate(const EnemyContext& ctx)
{}

void BossEnemy::OnStageChanged(BossStage, BossStage, const EnemyContext&)
{}

BossStage BossEnemy::GetStage() const
{
    return m_stage;
}

float BossEnemy::GetStageTimer() const
{
    return m_stageTimer;
}

void BossEnemy::BeginNextAction(const EnemyContext& ctx)
{
    // 選んだ行動の設定を保持する
    m_timing = SelectNextAction(ctx);

    m_timing.windUpSeconds = std::max(
		0.0f, m_timing.windUpSeconds);

    m_timing.activeSeconds = std::max(
        0.0f, m_timing.activeSeconds);

    m_timing.recoverySeconds = std::max(
        0.0f, m_timing.recoverySeconds);

    // 初回の待機時間は、次の行動では使用しない
    m_firstWaitSeconds = 0.0f;

    ChangeStage(BossStage::WindUp, ctx);
}

void BossEnemy::ChangeStage(BossStage newStage, const EnemyContext& ctx)
{
    if (m_stage == newStage)
    {
        return;
    }

    const BossStage previous = m_stage;

    // 攻撃判定の解除などを必ず実行する
    if (previous == BossStage::Active)
    {
        OnActionEnd();
    }

    m_stage = newStage;
    m_stageTimer = 0.0f;

    OnStageChanged(previous, newStage, ctx);

    // 発射など、一度だけ実行する処理
    if (newStage == BossStage::Active)
    {
        OnActionStart(ctx);
    }
}
