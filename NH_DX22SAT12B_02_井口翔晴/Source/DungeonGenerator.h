#pragma once
#include <random>
#include <vector>
#include "DungeonMap.h"

// 生成の設定
struct DungeonParams
{
	int width = 40;
	int height = 30;

	int roomAttempts = 60;	// 部屋を配置しようとする回数

	int minRoomWidth =  5;	// 部屋の大きさ
	int maxRoomWidth =  9;
	int minRoomHeight = 4;
	int maxRoomHeight = 7;
	int roomPadding   = 1;	// 部屋同士の間に空ける壁の厚さ

	int corridorWidth	= 2;	// 通路の幅
	int extraCorridors	= 2;	// 全部屋を繋いだ後に足す通路の本数
};

class DungeonGenerator
{
public:
	/// <summary>
	/// 失敗したらシードを変えて作り直す。
	/// 必ず検証を通ったマップを返す
	/// </summary>
	static DungeonMap Generate(
		const DungeonParams& params,
		unsigned int seed);

	/// <summary>
	/// 1回だけ生成して、検証を通ればtrueを返す
	/// ストレステストで失敗率を調べるために公開にする
	/// </summary>
	static bool TryGenerate(
		const DungeonParams& params,
		unsigned int seed,
		DungeonMap& out);

	/// <summary>
	/// 外周が壁か、全部の床がスタートから到達できるかなどを調べる
	/// </summary>
	static bool Validate(const DungeonMap& map);

	/// <summary>
	/// (sx,sy)から床だけをたどった歩数
	/// 到達できないタイルは-1
	/// 添え字は y * width + x
	/// </summary>
	static std::vector<int> CalcDistances(
		const DungeonMap& map, 
		int sx, 
		int sy);

private:

	/// <summary>
	/// フロアの配置
	/// </summary>
	static void PlaceRooms(
		DungeonMap& map,
		const DungeonParams& params,
		std::mt19937 &rng);

	/// <summary>
	/// フロア同士の接続
	/// </summary>
	static void ConnectRooms(
		DungeonMap& map,
		const DungeonParams& params,
		std::mt19937 &rng);

	/// <summary>
	/// 通路を掘る
	/// </summary>
	static void CarveCorridor(
		DungeonMap& map,
		int x1, int y1, int x2,int y2,
		int width,
		std::mt19937& rng);

	/// <summary>
	/// 開始位置と階段の設置
	/// </summary>
	/// <param name="map"></param>
	static void PlaceStartAndStairs(DungeonMap& map);

	/// <summary>
	/// 
	/// </summary>
	/// <param name="params"></param>
	/// <returns></returns>
	static DungeonMap MakeFallBack(const DungeonParams& params);

};