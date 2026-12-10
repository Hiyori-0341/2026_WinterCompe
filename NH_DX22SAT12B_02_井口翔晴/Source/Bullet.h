#pragma once
#include <DirectXMath.h>

/// <summary>
/// ’eˆê”­•ª‚Ìó‘Ô‚ÆˆÚ“®‚ğŠÇ—‚·‚éƒNƒ‰ƒX
/// </summary>
class Bullet
{
public:
	Bullet(
		const DirectX::XMFLOAT3& pos,
		const DirectX::XMFLOAT3& dir,
		float speed,
		float lifeTime,
		float radius);

	void Update(float deltaTime);

	bool IsAlive() const;
	void Kill();

	const DirectX::XMFLOAT3& GetPos() const;
	const DirectX::XMFLOAT3& GetPreviousPos() const;
	float GetRadius() const;

private:
	DirectX::XMFLOAT3 m_pos;
	DirectX::XMFLOAT3 m_previousPos;
	DirectX::XMFLOAT3 m_velocity;
	float m_life;
	float m_radius;

};
