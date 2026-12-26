#include "Bullet.h"

Bullet::Bullet(const ShotRequest& shot)
	: m_pos(shot.pos)
	, m_previousPos(shot.pos)
	, m_velocity{ 
		shot.dir.x * shot.speed,
		shot.dir.y * shot.speed, 
		shot.dir.z * shot.speed }
	, m_life(shot.lifeTime)
	, m_radius(shot.radius)
	, m_damage(shot.damage)
{
}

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

float Bullet::GetDamage() const
{
	return m_damage;
}