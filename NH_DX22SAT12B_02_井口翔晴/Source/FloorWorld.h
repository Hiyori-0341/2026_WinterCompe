#pragma once

#include <DirectXMath.h>

#include "DungeonMap.h"
#include "DungeonRenderer.h"
#include "FloorRule.h"
#include "ReturnGate.h"

class Camera;

class FloorWorld
{
    friend class SuspendSystem;
public:
	void Build(const FloorRule& rule, unsigned int seed);

	void Draw(
		const Camera& camera,
		const DirectX::XMFLOAT3& playerPos);

	const DungeonMap& GetMap() const;

	DirectX::XMFLOAT3 GetStartPosition() const;
	DirectX::XMFLOAT3 GetReturnGatePosition() const;
	DirectX::XMFLOAT3 GetBossSpawnPosition() const;


	bool IsOnStairs(const DirectX::XMFLOAT3& pos) const;
	bool IsOnReturnGate(const DirectX::XMFLOAT3& pos) const;

private:
	void BuildRest();
	void BuildBoss();

	int m_bossSpawnX = 0;
	int m_bossSpawnY = 0;


	DungeonMap m_map;
	DungeonRenderer m_renderer;

	ReturnGate m_returnGate;
};