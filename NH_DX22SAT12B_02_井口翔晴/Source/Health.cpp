#include "Health.h"

Health::Health(float maxValue)
	: m_max(maxValue)
	, m_current(maxValue)
{}

void Health::TakeDamage(float damage)
{
	if (damage <= 0.0f || IsDead())		return;

	m_current -= damage;

	if (m_current < 0.0f)	m_current = 0.0f;
}

void Health::Heal(float amount)
{
	if (amount <= 0.0f || IsDead())		return;

	m_current += amount;

	if (m_current > m_max)	m_current = m_max;
}

void Health::Reset()
{
	m_current = m_max;
}

float Health::Get() const
{
	return m_current;
}

float Health::GetMax() const
{
	return m_max;
}	

float Health::GetRatio() const
{

	return m_max > 0.0f
		? m_current / m_max
		: 0.0f;
}

bool Health::IsDead() const
{
	return m_current <= 0.0f;
}