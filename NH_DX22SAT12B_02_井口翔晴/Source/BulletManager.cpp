#include "BulletManager.h"
#include "Camera.h"
#include "Geometory.h"
#include "DirectX.h"
#include <algorithm>

void BulletManager::Spawn(const DirectX::XMFLOAT3& pos, const DirectX::XMFLOAT3& dir, float speed, float lifeTime, float radius)
{
	m_bullets.emplace_back(pos, dir, speed, lifeTime, radius);
}

void BulletManager::Update(float deltaTime)
{
	for (auto& bullets : m_bullets)	bullets.Update(deltaTime);

	m_bullets.erase(
		std::remove_if(
			m_bullets.begin(),
			m_bullets.end(),
			[](const Bullet& bullet) { return !bullet.IsAlive(); }),
		m_bullets.end());
}

void BulletManager::Draw(const Camera& camera) const
{
	if (m_bullets.empty()) return;

	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());
	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);

	for (const Bullet& bullets : m_bullets)
	{
		if (!bullets.IsAlive()) continue;

		const auto pos = bullets.GetPos();
		const auto radius = bullets.GetRadius() * 2.0f;

		DirectX::XMFLOAT4X4 world;
		DirectX::XMStoreFloat4x4(
			&world,
			DirectX::XMMatrixTranspose(
				DirectX::XMMatrixScaling(radius, radius, radius) *
				DirectX::XMMatrixTranslation(pos.x, pos.y, pos.z)));

		Geometory::SetWorld(world);
		if (m_useColor)
		Geometory::DrawSphere(m_color);
		else
		Geometory::DrawSphere();
	}
}

void BulletManager::Clear()
{
	m_bullets.clear();
}

std::vector<Bullet>& BulletManager::GetBullets()
{
	return m_bullets;
}

void BulletManager::SetColor(const DirectX::XMFLOAT4& color)
{
	m_color = color;
	m_useColor = true;
}
