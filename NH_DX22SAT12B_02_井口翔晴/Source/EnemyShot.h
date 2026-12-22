#pragma once
#include <DirectXMath.h>

struct ShotRequest
{
	DirectX::XMFLOAT3 pos;
	DirectX::XMFLOAT3 dir;
	float speed;
	float lifeTime;
	float radius;
};