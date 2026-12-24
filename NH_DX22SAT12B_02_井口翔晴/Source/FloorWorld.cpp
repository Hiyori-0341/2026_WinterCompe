#include "FloorWorld.h"
#include "DungeonGenerator.h"

namespace
{
	bool IsOnTile(
		const DirectX::XMFLOAT3& pos,
		int targetX,
		int targetY)
	{
		int x, y;
		DungeonMap::WorldToTile(pos, x, y);

		return x == targetX && y == targetY;
	}
}


void FloorWorld::Build(
    const FloorRule& rule,
    unsigned int seed)
{
    m_returnGate.Clear();

    if (rule.type == FloorType::Rest)
    {
        BuildRest();
        return;
    }

    DungeonParams params;
    m_map = DungeonGenerator::Generate(params, seed);
}

void FloorWorld::BuildRest()
{
    constexpr int MAP_WIDTH = 25;
    constexpr int MAP_HEIGHT = 25;

    // The side areas of the hall remain available for future shops.
    const Room hall{1, 6, 23, 13};
    const Room rearAlcove{9, 1, 7, 5};
    const Room frontAlcove{9, 19, 7, 5};

    m_map = DungeonMap(MAP_WIDTH, MAP_HEIGHT);
    m_map.rooms = {hall, rearAlcove, frontAlcove};

    // Three connected rectangles form the hall and its two alcoves.
    for (const Room& room : m_map.rooms)
    {
        m_map.FillRect(
            room.x, room.y, room.width, room.height,
            TileType::Floor);
    }

    m_map.startX = hall.CenterX();
    m_map.startY = hall.CenterY();

    // Forward is world +Z (positive tile Y).
    m_map.stairsX = frontAlcove.CenterX();
    m_map.stairsY = frontAlcove.y + frontAlcove.height - 2;

    m_returnGate.Place(
        rearAlcove.CenterX(), rearAlcove.y + 1);
}

void FloorWorld::Draw(
	const Camera& camera, 
	const DirectX::XMFLOAT3& playerPos)
{
	m_renderer.Draw(camera, m_map, playerPos);
	m_returnGate.Draw(camera);
}

const DungeonMap& FloorWorld::GetMap() const
{
	return m_map;
}

DirectX::XMFLOAT3 FloorWorld::GetStartPosition() const
{
	return DungeonMap::TileToWorld(
		m_map.startX,m_map.startY);
}

DirectX::XMFLOAT3 FloorWorld::GetReturnGatePosition() const
{
	return m_returnGate.GetPosition();
}

bool FloorWorld::IsOnStairs(const DirectX::XMFLOAT3& pos) const
{
	return IsOnTile(pos, m_map.stairsX, m_map.stairsY);
}

bool FloorWorld::IsOnReturnGate(const DirectX::XMFLOAT3& pos) const
{
	return m_returnGate.IsPlayerOn(pos);
}
