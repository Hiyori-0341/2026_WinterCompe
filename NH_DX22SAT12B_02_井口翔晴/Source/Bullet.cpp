#include "Bullet.h"

Bullet::Bullet(
	const DirectX::XMFLOAT3& pos,
	const DirectX::XMFLOAT3& dir,
	float speed, 
	float lifeTime, 
	float radius)
	: m_pos(pos)
	, m_previousPos(pos)
	, m_velocity{ dir.x * speed, dir.y * speed, dir.z * speed }
	, m_life(lifeTime)
	, m_radius(radius)
{}

void Bullet::Update(float deltaTime)
{
	// ‘O‰ñ‚ÌˆÊ’u‚ð•Û‘¶
	m_previousPos = m_pos;

	m_pos.x += m_velocity.x * deltaTime;
	m_pos.y += m_velocity.y * deltaTime;
	m_pos.z += m_velocity.z * deltaTime;

	m_life -= deltaTime;
}

bool Bullet::IsAlive() const { return m_life > 0.0f; }
void Bullet::Kill() { m_life = 0.0f; }

const DirectX::XMFLOAT3& Bullet::GetPos() const
{
	return m_pos;
}

const DirectX::XMFLOAT3& Bullet::GetPreviousPos() const
{
	return m_previousPos;
}

float Bullet::GetRadius() const
{
	return m_radius;
}
