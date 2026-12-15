#pragma once
#include <DirectXMath.h>

class Camera;

class Target
{
public:
	void Draw(const Camera& camera);

	const DirectX::XMFLOAT3& GetPos() const;
	float GetRadius() const;
	bool IsAlive() const;

	void TakeDamage(float damage);

	void SetPos(const DirectX::XMFLOAT3& pos);

private:
	DirectX::XMFLOAT3 m_pos{0.0f,0.5f,4.0f};
	float m_radius = 0.5f;
	float m_health = 3.0f;

};