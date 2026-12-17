#pragma once
#include <DirectXMath.h>

class Camera;
class DungeonMap;

// ダンジョンの床と壁を描画するクラス
// Mapの中身は変更しない
// 描画するのは中心の周囲のみで、画面外は描画しない
class DungeonRenderer
{
public:
	void Draw(
		const Camera& camera, const DungeonMap& map,
		const DirectX::XMFLOAT3& center) const;

private:
	void DrawFloorTile(int x, int y) const;
	void DrawWallTile(int x, int y) const;
	void DrawStairsTile(int x, int y) const;

	// 箱を中心位置と大きさを指定して設置する
	static void SetBoxWorld(float centerX, float centerY, float centerZ,
							float sizeX, float sizeY, float sizeZ);

	// 壁のタイルでかつ、周囲八マスのどこかが床の時true
	static bool IsVisibleWall(const DungeonMap& map, int x, int y);	
};