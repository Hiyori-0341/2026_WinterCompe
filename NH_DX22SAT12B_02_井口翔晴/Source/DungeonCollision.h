#pragma once
#include <DirectXMath.h>

class DungeonMap;

class DungeonCollision
{
public:

	static DirectX::XMFLOAT3 PushOutCircle(
		const DungeonMap& map, const DirectX::XMFLOAT3& pos, float radius);

	static bool IsWallAt(const DungeonMap& map, const DirectX::XMFLOAT3& pos);

private:

	static void PushOutFromTile(int tileX, int tileY, float radius,
		float& posX, float& posZ);

};