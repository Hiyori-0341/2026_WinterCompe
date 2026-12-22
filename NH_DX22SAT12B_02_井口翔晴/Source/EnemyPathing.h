#pragma once
#include <vector>
#include <DirectXMath.h>

class DungeonMap;

// 敵が、壁を回り込んでプレイヤーへ向かうための補助。
// 考え方: プレイヤーのタイルからの歩数を、マップ全体で1回求めておく(distanceField)。
//         敵は、今いるタイルの周りで、歩数が小さい方へ進めば、必ずプレイヤーに着く。
class EnemyPathing
{
public:
	// プレイヤーのいるタイルからの歩数を、全タイルについて求める
	static std::vector<int> BuildDistanceField(const DungeonMap& map, const DirectX::XMFLOAT3& playerPos);

	// pos のいるタイルの、プレイヤーまでの歩数。床の上でなければ -1
	static int GetSteps(const DungeonMap& map, const std::vector<int>& field, const DirectX::XMFLOAT3& pos);

	// from から to まで、半径 radius の円が、壁に当たらずに直進できるか
	static bool HasClearPath(const DungeonMap& map,
		const DirectX::XMFLOAT3& from, const DirectX::XMFLOAT3& to, float radius);

	// 今の位置から、次に向かう地点を返す。
	// 直進できるならプレイヤーの位置、できないなら、歩数が減る隣のタイルの中心。
	static DirectX::XMFLOAT3 NextWaypoint(const DungeonMap& map, const std::vector<int>& field,
		const DirectX::XMFLOAT3& pos, const DirectX::XMFLOAT3& playerPos, float radius);
};
