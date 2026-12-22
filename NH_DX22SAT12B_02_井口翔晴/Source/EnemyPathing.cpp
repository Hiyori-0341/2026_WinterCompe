#include "EnemyPathing.h"
#include "DungeonMap.h"
#include "DungeonGenerator.h"
#include "DungeonCollision.h"
#include <cmath>

std::vector<int> EnemyPathing::BuildDistanceField(const DungeonMap& map, const DirectX::XMFLOAT3& playerPos)
{
	int tileX, tileY;
	DungeonMap::WorldToTile(playerPos, tileX, tileY);

	// 作ってある幅優先探索をそのまま使える
	return DungeonGenerator::CalcDistances(map, tileX, tileY);
}

int EnemyPathing::GetSteps(const DungeonMap& map, const std::vector<int>& field, const DirectX::XMFLOAT3& pos)
{
	int tileX, tileY;
	DungeonMap::WorldToTile(pos, tileX, tileY);

	// 範囲外なら-1
	if (!map.InBounds(tileX, tileY))	return -1;

	const size_t index = static_cast<size_t>(tileY) * map.GetWidth() + tileX;
	if (index >= field.size())	return -1;

	return field[index];
}

bool EnemyPathing::HasClearPath(const DungeonMap& map,
	const DirectX::XMFLOAT3& from, const DirectX::XMFLOAT3& to, float radius)
{
	const float dx = to.x - from.x;
	const float dz = to.z - from.z;
	const float len = std::sqrt(dx * dx + dz * dz);
	if (len < 0.0001f)	return true;

	const float dirX = dx / len;
	const float dirZ = dz / len;

	const float perpX = -dz / len;
	const float perpZ = dx / len;

	constexpr float STEP = 0.2f;

	for (float d = 0.0f; ;d += STEP)
	{
		const float t = (d < len) 
			? d 
			: len;

		const float posX = from.x + dirX * t;
		const float posZ = from.z + dirZ * t;

		const DirectX::XMFLOAT3
			centerPos{ posX, from.y, posZ };

		const DirectX::XMFLOAT3 
			leftPos{ posX + perpX * radius, from.y, posZ + perpZ * radius };

		const DirectX::XMFLOAT3
			rightPos{ posX - perpX * radius, from.y, posZ - perpZ * radius };

		if (DungeonCollision::IsWallAt(map, centerPos) || 
			DungeonCollision::IsWallAt(map, leftPos) || 
			DungeonCollision::IsWallAt(map, rightPos))
		{
			return false;
		}
		if (d >= len)	break;

	}

	return true;
}

DirectX::XMFLOAT3 EnemyPathing::NextWaypoint(const DungeonMap& map, const std::vector<int>& field,
	const DirectX::XMFLOAT3& pos, const DirectX::XMFLOAT3& playerPos, float radius)
{
	// 直進できるならプレイヤーにまっすぐ向かう
	if ( HasClearPath(map, pos, playerPos, radius))
	{
		return playerPos;
	}

	// 今のタイルの歩数 0以下ならプレイヤーへ向かう
	const int current = GetSteps(map, field, pos);
	if (current <= 0)
	{
		return playerPos;
	}

	int tileX, tileY;
	DungeonMap::WorldToTile(pos, tileX, tileY);

	// 上下左右のうち歩数が一番小さいタイルの中心を返す
	static const int DX[4] = { 0, 0, -1, 1 };	
	static const int DY[4] = { -1, 1, 0, 0 };

	int bestX = -1, bestY = -1;
	int bestSteps = current;

	for (int i = 0; i < 4; ++i)
	{
		const int nx = tileX + DX[i];
		const int ny = tileY + DY[i];
		if (!map.InBounds(nx, ny))	continue;

		const int steps = field[static_cast<size_t>(ny) * map.GetWidth() + nx];
		if (steps < 0)	continue;
		if (steps >= bestSteps)	continue;

		bestSteps = steps;
		bestX = nx;
		bestY = ny;
	}

	// 見つからなければプレイヤーへむかう
	if (bestX < 0)	return playerPos;

	DirectX::XMFLOAT3 wayPoint = DungeonMap::TileToWorld(bestX, bestY);
	wayPoint.y = pos.y;	// 高さは変えない

	return wayPoint;
}
