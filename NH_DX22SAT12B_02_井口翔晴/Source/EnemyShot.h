#pragma once
#include <DirectXMath.h>

struct ShotRequest
{
	DirectX::XMFLOAT3 pos{};
	DirectX::XMFLOAT3 dir{};

	float speed    = 12.0f;
	float lifeTime = 1.5f;
	float radius   = 0.15f;

	float damage = 0.0f;
};