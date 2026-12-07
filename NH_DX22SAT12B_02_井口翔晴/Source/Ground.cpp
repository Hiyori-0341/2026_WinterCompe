// Ground.cpp
#include "Ground.h"
#include "Camera.h"
#include "Geometory.h"
#include "DirectX.h"

void Ground::Draw(const Camera& camera)
{
	constexpr int halfCount = 20;
	constexpr float spacing = 1.0f;
	constexpr float extent = halfCount * spacing;

	DirectX::XMFLOAT4X4 world;

	DirectX::XMStoreFloat4x4(
		&world,
		DirectX::XMMatrixIdentity());

	Geometory::SetWorld(world);
	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());

	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);

	const DirectX::XMFLOAT4 gridColor{ 0.35f,0.35f,0.35f,1.0f };

	for (int i = -halfCount; i <= halfCount; ++i)
	{
		const float pos = i * spacing;

		// X•ûŒü‚ÉL‚Ñ‚éü
		Geometory::AddLine(
			{ -extent, 0.0f, pos },
			{  extent, 0.0f, pos },
			gridColor
		);

		// Z•ûŒü‚ÉL‚Ñ‚éü
		Geometory::AddLine(
			{ pos, 0.0f, -extent },
			{ pos, 0.0f,  extent },
			gridColor
		);
	}

	Geometory::DrawLines();
}