#pragma once
#include <DirectXMath.h>
#include "Material.h"

// ここに落とす依頼、敵が倒れた位置に作成されて、DropManagerが受けとる
// 敵の管理と落ちているものの管理を繋ぐ役割を持つ
struct DropRequest
{
	DirectX::XMFLOAT3 pos;	// 落とす位置
	MaterialID material;
};

// 地面に落ちている素材
struct DropItem
{
	DirectX::XMFLOAT3 pos;
	MaterialID material;
	float age = 0.0f;
};