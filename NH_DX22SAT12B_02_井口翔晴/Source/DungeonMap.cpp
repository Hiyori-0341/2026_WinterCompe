#include "DungeonMap.h"
#include <cmath>

DungeonMap::DungeonMap()
	:DungeonMap(1,1)
{}

DungeonMap::DungeonMap(int width, int height)
	: m_width(width > 0 ? width : 1)
	, m_height(height > 0 ? height : 1)
	, m_tiles (
		static_cast<size_t>(m_width) 
		* static_cast<size_t>(m_height),
		TileType::Wall)
{}

bool DungeonMap::InBounds(int x, int y) const
{
	return x >= 0 && 
		x < m_width && 
		y >= 0 && 
		y < m_height;
}

TileType DungeonMap::Get(int x, int y) const
{
	if (!InBounds(x, y))	return TileType::Wall;

	return m_tiles[static_cast<size_t>(y) * m_width + x];
}

bool DungeonMap::IsFloor(int x, int y) const
{
	return Get(x,y) == TileType::Floor;
}

bool DungeonMap::IsRoom(int x, int y) const
{
	for (const auto& room : rooms)
	{
		if (x >= room.x && x < room.x + room.width &&
			y >= room.y && y < room.y + room.height)
		{
			return true;
		}
	}

	return false;
}

void DungeonMap::Set(int x, int y, TileType type)
{
	if (!InBounds(x, y)) return;
	m_tiles[static_cast<size_t>(y) * m_width + x] = type;
}

void DungeonMap::FillRect(int x, int y, int width, int height, TileType type)
{
	for (int dy = 0; dy < height; ++dy)
	{
		for (int dx = 0; dx < width; ++dx)
		{
			Set(x + dx, y + dy, type);
		}
	}
}

DirectX::XMFLOAT3 DungeonMap::TileToWorld(int x, int y)
{
	return {
		static_cast<float>(x),
		0.0f,
		static_cast<float>(y)
	};
}

void DungeonMap::WorldToTile(const DirectX::XMFLOAT3& pos, int& x, int& y)
{
	x = static_cast<int>(std::floor(pos.x + 0.5f));
	y = static_cast<int>(std::floor(pos.z + 0.5f));
}

int DungeonMap::GetWidth() const
{
	return m_width;
}

int DungeonMap::GetHeight() const
{
	return m_height;
}