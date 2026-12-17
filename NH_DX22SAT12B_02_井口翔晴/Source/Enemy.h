#pragma once
#include <DirectXMath.h>
#include "Health.h"
#include "Material.h"

class Camera;
class DungeonMap;

// 敵の基底クラス
// 位置・半径・体力・接触攻撃の間隔を持つ
// 毎フレームの更新はUpdateで決め、敵ごとの更新はUpdateAIで行う
// 1.タイマーを進める
// 2.UpdateAIで種類ごとの動きを決めて、m_posを動かす
// 3.壁にめり込んでいる場合は押し出す
class Enemy
{
public:
	Enemy(const DirectX::XMFLOAT3& pos, float radius, float maxHealth);
	virtual ~Enemy() = default;

	void Update(float deltaTime,
				const DirectX::XMFLOAT3& playerPos,
				const DungeonMap& map);
	
	virtual void Draw(const Camera& camera) const;

	void TakeDamage(float damage);
	bool IsAlive()const;

	const DirectX::XMFLOAT3& GetPos() const;
	float GetRadius() const;

	// 接触攻撃 間隔が過ぎていれば攻撃できる
	// 攻撃したらOnAttackedを呼び、間隔を数えなおす
	bool CanAttack() const;
	void OnAttacked();
	float GetContactDamage() const;

	MaterialID GetDropMaterial() const;
	float GetDropRate() const;

protected:

	virtual void UpdateAI(
		float deltaTime,
		const DirectX::XMFLOAT3& playerPos,
		const DungeonMap& map) = 0;

protected:
	DirectX::XMFLOAT3 m_pos;
	float m_radius;
	Health m_health;

	float m_contactDamage;
	float m_attackInterval;
	float m_attackTimer;

	MaterialID m_dropMaterial;
	float m_dropRate;
};