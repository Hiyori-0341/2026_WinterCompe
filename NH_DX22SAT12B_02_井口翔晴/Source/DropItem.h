#pragma once
#include <DirectXMath.h>
#include "InventoryItem.h"
#include <cstdint>

using DropID = std::uint64_t;

// ここに落とす依頼、敵が倒れた位置に作成されて、DropManagerが受けとる
// 敵の管理と落ちているものの管理を繋ぐ役割を持つ
struct DropRequest
{
	DirectX::XMFLOAT3 pos;	// 落とす位置
	InventoryItem item{};
};

// 地面に落ちている素材
struct DropItem
{
	DropID id = 0;

	DirectX::XMFLOAT3 pos;
	InventoryItem item{};
	float age = 0.0f;
};

struct NearbyWeapon
{
	DropID id;
	WeaponInstance weapon;
};