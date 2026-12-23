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
	// 最初は全種類で既存の生成処理を使用する
	DungeonParams params;
	m_map = DungeonGenerator::Generate(params, seed);

	m_hasReturnGate = false;
	m_returnGateX = 0;
	m_returnGateY = 0;

	if (rule.canReturn)
	{
		// 現在の配置方法を引き継ぎ、
		// room1 を読む前に要素数を確認する
		if(m_map.rooms.size() >= 2)
		{
			const Room& room1 = m_map.rooms[1];
			m_returnGateX = room1.CenterX();
			m_returnGateY = room1.CenterY();
		}
		else
		{
			// 部屋が少ない場合は不正アクセスしないようにする
			m_returnGateX = m_map.startX;
			m_returnGateY = m_map.startY;
		}

		// Keep the return gate separate from the stairs.
		if (m_returnGateX == m_map.stairsX &&
			m_returnGateY == m_map.stairsY)
		{
			m_returnGateX = m_map.startX;
			m_returnGateY = m_map.startY;
		}

		m_hasReturnGate = true;
	}
}

void FloorWorld::Draw(
	const Camera& camera, 
	const DirectX::XMFLOAT3& playerPos)
{
	m_renderer.Draw(camera, m_map, playerPos);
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
	return DungeonMap::TileToWorld(
		m_returnGateX, m_returnGateY);
}

bool FloorWorld::IsOnStairs(const DirectX::XMFLOAT3& pos) const
{
	return IsOnTile(pos, m_map.stairsX, m_map.stairsY);
}

bool FloorWorld::IsOnReturnGate(const DirectX::XMFLOAT3& pos) const
{
	return m_hasReturnGate &&
		IsOnTile(pos, m_returnGateX, m_returnGateY);
}
