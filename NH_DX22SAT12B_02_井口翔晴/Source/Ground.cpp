// Ground.cpp
#include "Ground.h"
#include "Camera.h"
#include "Geometory.h"
#include "DirectX.h"

constexpr int   HALF_COUNT = 20;
constexpr float SPACING = 1.0f;
constexpr float EXTENT = HALF_COUNT * SPACING;


void Ground::Draw(const Camera& camera)
{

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

	for (int i = -HALF_COUNT; i <= HALF_COUNT; ++i)
	{
		const float pos = i * SPACING;

		// X•ûŒü‚ÉL‚Ñ‚éü
		Geometory::AddLine(
			{ -EXTENT, 0.0f, pos },
			{  EXTENT, 0.0f, pos },
			gridColor
		);

		// Z•ûŒü‚ÉL‚Ñ‚éü
		Geometory::AddLine(
			{ pos, 0.0f, -EXTENT },
			{ pos, 0.0f,  EXTENT },
			gridColor
		);
	}

	Geometory::DrawLines();
}