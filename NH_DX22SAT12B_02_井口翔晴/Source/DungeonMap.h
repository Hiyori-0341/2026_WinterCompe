#pragma once
#include <vector>
#include <DirectXMath.h>

enum class TileType
{
	Wall,
	Floor
};

struct Room
{
	int x = 0;
	int y = 0;
	int width = 0;
	int height = 0;

	int CenterX() const
	{
		return x + width / 2;
	}

	int CenterY() const
	{
		return y + height / 2;
	}
};


/// <summary>
/// ダンジョン１階層分のデータ
/// 座標の決まり
/// タイル(x,y)の中心　＝　ワールド(x,0,y) 1タイル1メートル
/// タイルyが大きいほど画面の上
/// </summary>
class DungeonMap
{
    friend class SuspendSystem;
public:
	DungeonMap();
	DungeonMap(int width, int height);

	int GetWidth() const;
	int GetHeight() const;

	bool InBounds(int x, int y) const;

	// 範囲外を壁として扱う
	TileType Get(int x, int y) const;
	bool IsFloor(int x, int y) const;

	bool IsRoom(int x, int y) const;

	// 範囲外は何もしない
	void Set(int x, int y, TileType type);
	void FillRect(int x, int y, int width, int height, TileType type);

	// タイルとワールド座標の変換
	static DirectX::XMFLOAT3 TileToWorld(int x, int y);
	static void WorldToTile(const DirectX::XMFLOAT3& pos, int& x, int& y);

public:
	std::vector<Room> rooms;
	int startX = 0;
	int startY = 0;
	int stairsX = 0;
	int stairsY = 0;

private:
	int m_width;
	int m_height;
	std::vector<TileType> m_tiles;	//y * width * x

};