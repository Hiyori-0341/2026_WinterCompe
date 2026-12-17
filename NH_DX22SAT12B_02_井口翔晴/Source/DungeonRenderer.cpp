#include "DungeonRenderer.h"
#include "Camera.h"
#include "DungeonMap.h"
#include "Geometory.h"
#include "DirectX.h"

namespace
{
	constexpr float WALL_HEIGHT = 0.8f;	// 壁の高さ
	constexpr float FLOOR_THICKNESS = 0.1f;	// 床の厚み
	constexpr int DRAW_RADIUS = 12;		// 描画するタイルの半径
}

void DungeonRenderer::Draw(const Camera& camera, const DungeonMap& map, const DirectX::XMFLOAT3& center) const
{
	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());
	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);

	// 中心のタイル座標を求める
	int centerX, centerY;
	DungeonMap::WorldToTile(center, centerX, centerY);


	// 描く範囲 = 中心 ± DRAW_RADIUS (マップの外である0未満、幅、高さ以上は除く)
	int minX = centerX - DRAW_RADIUS;
	int maxX = centerX + DRAW_RADIUS;
	int minY = centerY - DRAW_RADIUS;
	int maxY = centerY + DRAW_RADIUS;
	if (minX < 0) minX = 0;
	if (minY < 0) minY = 0;
	if (maxX >= map.GetWidth()) maxX = map.GetWidth() - 1;
	if (maxY >= map.GetHeight()) maxY = map.GetHeight() - 1;

	// 描画範囲のタイルをループする
	for (int y = minY; y <= maxY; ++y)
	{
		for (int x = minX; x <= maxX; ++x)
		{
			if (x == map.stairsX && y == map.stairsY)
			{
				// 階段描画
				DrawStairsTile(x, y);
			}
			else if (map.IsFloor(x, y))
			{
				// 床描画
				DrawFloorTile(x, y);
			}
			else if (IsVisibleWall(map, x, y))
			{
				//壁描画
				DrawWallTile(x, y);
			}
		}
	}
}

void DungeonRenderer::DrawFloorTile(int x, int y) const
{
	// タイルの中心のワールド座標を求める
	const DirectX::XMFLOAT3 pos = DungeonMap::TileToWorld(x, y);

	// 床のパラメータを設定する
	float sizeX = 1.0f;
	float sizeY = FLOOR_THICKNESS;
	float sizeZ = 1.0f;

	// 上面が y=0 になるように、中心のy座標を調整する
	const float centerY = -sizeY * 0.5f;

	SetBoxWorld(
		pos.x, centerY, pos.z,
		sizeX, sizeY, sizeZ);

	// 床を描画する
	// 床：暗い青
	Geometory::DrawBox({ 0.20f, 0.30f, 0.40f, 1.0f });

}

void DungeonRenderer::DrawWallTile(int x, int y) const
{
	// タイルの中心のワールド座標を求める
	const DirectX::XMFLOAT3 pos = DungeonMap::TileToWorld(x, y);

	// 壁のパラメータを設定する
	float sizeX = 1.0f;
	float sizeY = WALL_HEIGHT;
	float sizeZ = 1.0f;

	// 上面が y=0 になるように、中心のy座標を調整する
	const float centerY = sizeY * 0.5f;

	SetBoxWorld(
		pos.x, centerY, pos.z,
		sizeX, sizeY, sizeZ);

	// 壁を描画する
	// 壁：明るい茶色
	Geometory::DrawBox({ 0.75f, 0.60f, 0.40f, 1.0f });

}

void DungeonRenderer::DrawStairsTile(int x, int y) const
{
	// タイルの中心座標を求める
	const DirectX::XMFLOAT3 pos = DungeonMap::TileToWorld(x, y);

	// 階段のパラメータを設定(床と同じ)
	float sizeX = 1.0f;
	float sizeY = FLOOR_THICKNESS;
	float sizeZ = 1.0f;

	// 上面が y=0 になるように、中心のy座標を調整する
	const float centerY = -sizeY * 0.5f;

	SetBoxWorld(
		pos.x, centerY, pos.z,
		sizeX, sizeY, sizeZ);

	//描画
	Geometory::DrawBox({1.0f,1.0f,1.0f,1.0f});
}

void DungeonRenderer::SetBoxWorld(float centerX, float centerY, float centerZ, float sizeX, float sizeY, float sizeZ)
{
	// ワールド行列を作る
	DirectX::XMMATRIX world;
	world = DirectX::XMMatrixScaling(sizeX, sizeY, sizeZ) *
		DirectX::XMMatrixTranslation(centerX, centerY, centerZ);

	// ワールド行列を設定する
	DirectX::XMFLOAT4X4 worldFloat4x4;
	DirectX::XMStoreFloat4x4(&worldFloat4x4, world);

	// ワールド行列をジオメトリに設定する
	DirectX::XMStoreFloat4x4(&worldFloat4x4, DirectX::XMMatrixTranspose(world));
	Geometory::SetWorld(worldFloat4x4);

}

bool DungeonRenderer::IsVisibleWall(const DungeonMap& map, int x, int y)
{
	// x,yが床ならfalse
	if (map.IsFloor(x, y)) return false;

	// 周囲八マスのどこかが床ならtrue
	if (map.IsFloor(x, y + 1) ||
		map.IsFloor(x, y - 1) ||
		map.IsFloor(x + 1, y) ||
		map.IsFloor(x - 1, y) ||
		map.IsFloor(x + 1, y + 1) ||
		map.IsFloor(x - 1, y + 1) ||
		map.IsFloor(x + 1, y - 1) ||
		map.IsFloor(x - 1, y - 1))
	{
		return true;
	}


	return false;
}
