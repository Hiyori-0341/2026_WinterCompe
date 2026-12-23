#pragma once

#include <DirectXMath.h>

#include "DungeonMap.h"
#include "DungeonRenderer.h"
#include "FloorRule.h"

class Camera;

class FloorWorld
{
public:
	void Build(const FloorRule& rule, unsigned int seed);

	void Draw(
		const Camera& camera,
		const DirectX::XMFLOAT3& playerPos);

	const DungeonMap& GetMap() const;

	DirectX::XMFLOAT3 GetStartPosition() const;
	DirectX::XMFLOAT3 GetReturnGatePosition() const;

	bool IsOnStairs(const DirectX::XMFLOAT3& pos) const;
	bool IsOnReturnGate(const DirectX::XMFLOAT3& pos) const;

private:
	DungeonMap m_map;
	DungeonRenderer m_renderer;

	bool m_hasReturnGate = false;
	int m_returnGateX = 0;
	int m_returnGateY = 0;
};