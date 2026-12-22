#pragma once
#include <vector>
#include <DirectXMath.h>

class DungeonMap;

// 敵が1フレームの更新で知っておくべき情報をまとめた物。
// 敵に必要な情報が増えたら、引数を増やさず、ここにメンバを足す。
struct EnemyContext
{
	float deltaTime;
	DirectX::XMFLOAT3 playerPos;
	const DungeonMap& map;

	// プレイヤーのいるタイルからの歩数(全タイル分)。添字は y * 幅 + x、到達できない所は -1。
	// EnemyManager が1フレームに1回だけ作り、全員で使い回す
	const std::vector<int>& distanceField;
};
