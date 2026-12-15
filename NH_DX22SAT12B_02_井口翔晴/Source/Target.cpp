#include "Target.h"
#include "Camera.h"
#include "Geometory.h"

void Target::Draw(const Camera& camera)
{
	if (!IsAlive()) return;
	DirectX::XMFLOAT4X4 world;
	DirectX::XMStoreFloat4x4(
		&world,
		DirectX::XMMatrixTranspose(
			DirectX::XMMatrixScaling(m_radius * 2.0f, m_radius * 2.0f, m_radius * 2.0f) *
			DirectX::XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z)));
	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());
	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);
	Geometory::SetWorld(world);
	Geometory::DrawSphere();
}


const DirectX::XMFLOAT3& Target::GetPos() const
{
	return m_pos;
}

float Target::GetRadius() const
{
	return m_radius;
}

bool Target::IsAlive() const
{
	return m_health > 0.0f;
}

void Target::TakeDamage(float damage)
{
	if (!IsAlive() || damage <= 0.0f) return;

	m_health -= damage;

	if(m_health < 0.0f)
	{
		m_health = 0.0f;
	}
}

void Target::SetPos(const DirectX::XMFLOAT3& pos)
{
	m_pos = pos;
}

