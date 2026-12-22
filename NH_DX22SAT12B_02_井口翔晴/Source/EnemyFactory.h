#pragma once
#include <memory>
#include <DirectXMath.h>
#include "Enemy.h"
#include "EnemyData.h"

// 敵の種類(EnemyType)から、敵を作る。
// EnemyManager が、すべての敵のヘッダを include しなくて済むようにするのが目的。
// 新しい敵を作ったら、EnemyFactory.cpp の Create に case を足すだけでよい。
class EnemyFactory
{
public:
	static std::unique_ptr<Enemy> Create(EnemyType type, const DirectX::XMFLOAT3& pos);
};
