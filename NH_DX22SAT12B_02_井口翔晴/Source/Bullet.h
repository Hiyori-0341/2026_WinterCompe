#pragma once
#include <DirectXMath.h>
#include "ShotRequest.h"

/// <summary>
/// ’eˆê”­•ª‚Ìó‘Ô‚ÆˆÚ“®‚ğŠÇ—‚·‚éƒNƒ‰ƒX
/// </summary>
class Bullet
{
    friend class SuspendSystem;
public:
	Bullet(const ShotRequest& shot);

	void Update(float deltaTime);

	bool IsAlive() const;
	void Kill();

	const DirectX::XMFLOAT3& GetPos() const;
	const DirectX::XMFLOAT3& GetPreviousPos() const;
	float GetRadius() const;

	float GetDamage() const;

private:
	DirectX::XMFLOAT3 m_pos;
	DirectX::XMFLOAT3 m_previousPos;
	DirectX::XMFLOAT3 m_velocity;
	float m_life;
	float m_radius;

	float m_damage;

};
