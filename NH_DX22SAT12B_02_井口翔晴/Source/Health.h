#pragma once

// 体力を管理するクラス、プレイヤー、敵の両方で使用可能
class Health
{
    friend class SuspendSystem;
public:
	explicit Health(float maxValue);

	/// <summary>
	/// ダメージを受ける、0以下、死亡時は何もしない
	/// </summary>
	/// <param name="damage"></param>
	void TakeDamage(float damage);

	/// <summary>
	/// 回復する、0以下、死亡時は何もしない
	/// </summary>
	/// <param name="amount"></param>
	void Heal(float amount);

	/// <summary>
	/// 全回復する
	/// </summary>
	void Reset();

	float Get() const;
	float GetMax() const;


	/// <summary>
	/// 現在地 / 最大値の比率を返す、死亡時は0を返す
	/// </summary>
	/// <returns></returns>
	float GetRatio() const;

	bool IsDead() const;

private:
	float m_max;
	float m_current;
};