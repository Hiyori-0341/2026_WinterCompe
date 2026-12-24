#include "ReturnGate.h"
#include "Camera.h"
#include "DungeonMap.h"
#include "Geometory.h"
#include "DirectX.h"

void ReturnGate::Place(int tileX, int tileY)
{
	m_active = true;
	m_tileX = tileX;
	m_tileY = tileY;
}

void ReturnGate::Clear()
{
	m_active = false;
	m_tileX = 0;
	m_tileY = 0;
}

bool ReturnGate::IsActive() const
{
	return m_active;
}

bool ReturnGate::IsPlayerOn(const DirectX::XMFLOAT3& playerPos) const
{
	if (!m_active)
	{
		return false;
	}

	int x, y;
	DungeonMap::WorldToTile(playerPos, x, y);

	return (x == m_tileX && y == m_tileY);
}

DirectX::XMFLOAT3 ReturnGate::GetPosition() const
{
	if (!m_active)
	{
		return { 0.0f, 0.0f, 0.0f };
	}
	return DungeonMap::TileToWorld(m_tileX, m_tileY);
}

void ReturnGate::Draw(const Camera& camera) const
{
	if (!m_active)
	{
		return;
	}

	const auto pos = GetPosition();

	DirectX::XMFLOAT4X4 world;

	DirectX::XMStoreFloat4x4(
		&world,
		DirectX::XMMatrixTranspose(
			DirectX::XMMatrixScaling(
				0.9f, 0.1f, 0.9f) *
			DirectX::XMMatrixTranslation(
				pos.x, 0.05f, pos.z)));

	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());
	Geometory::SetWorld(world);

	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);

	Geometory::DrawBox(
		{ 0.2f, 0.8f, 1.0f, 1.0f });
}