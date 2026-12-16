#include "DungeonCollision.h"
#include "DungeonMap.h"
#include <algorithm>
#include <cmath>

DirectX::XMFLOAT3 DungeonCollision::PushOutCircle(const DungeonMap& map, const DirectX::XMFLOAT3& pos, float radius)
{
	float x = pos.x;
	float z = pos.z;

	int tileX, tileY;
	DungeonMap::WorldToTile(pos, tileX, tileY);

	// 周囲3x3のタイルを調べる
	for (int dy = -1; dy <= 1; ++dy)
	{
		for (int dx = -1; dx <= 1; ++dx)
		{
			if (map.IsFloor(tileX + dx, tileY + dy)) continue;   // 床は飛ばす
			PushOutFromTile(tileX + dx, tileY + dy, radius, x, z);
		}
	}
	return {x,pos.y,z};
}

bool DungeonCollision::IsWallAt(const DungeonMap& map, const DirectX::XMFLOAT3& pos)
{
	// ワールド座標からタイル座標に変換
	// 床でなければtrue

	int tileX, tileY;
	DungeonMap::WorldToTile(pos, tileX, tileY);

	if (!map.IsFloor(tileX, tileY))
		return true;

    return false;
}

void DungeonCollision::PushOutFromTile(int tileX, int tileY, float radius, float& posX, float& posZ)
{
    // タイルは中心から±0.5の四角形
	const float minX = tileX - 0.5f;    
	const float maxX = tileX + 0.5f;
	const float minZ = tileY - 0.5f;
	const float maxZ = tileY + 0.5f;

	// 四角形の上で円の中心(x,z)に最も近い点を求める
	float closestX = std::max(minX, std::min(posX, maxX));
	float closestZ = std::max(minZ, std::min(posZ, maxZ));

	// 中心から最も近い点までの差(dx,dz)の二乗距離を求める
	float dx = posX - closestX;
	float dz = posZ - closestZ;

	// 距離がradius以上ならめりこんでいないのでreturn
	if (dx * dx + dz * dz >= radius * radius)
		return;

	// めり込んでいるので、円の中心を押し出す
	// 距離が0より大きいとき
	if (dx != 0.0f || dz != 0.0f)
	{
		// 距離を求める
		float distance = std::sqrt(dx * dx + dz * dz);
		float pushDistance = radius - distance;

		posX += (dx / distance) * pushDistance;
		posZ += (dz / distance) * pushDistance;
		return;
	}

	// 距離がほぼ0のとき
	const float toLeft   = std::abs(posX - minX);
	const float toRight  = std::abs(posX - maxX);
	const float toBottom    = std::abs(posZ - minZ);
	const float toTop = std::abs(posZ - maxZ);

	float smallest = toLeft;
	int side = 0;
	if (toRight < smallest) { smallest = toRight; side = 1; }
	if (toBottom < smallest) { smallest = toBottom; side = 2; }
	if (toTop < smallest) { smallest = toTop; side = 3; }

	if (side == 0)		posX = minX - radius;
	else if (side == 1) posX = maxX + radius;
	else if (side == 2) posZ = maxZ + radius;
	else if (side == 3) posZ = minZ - radius;

}
