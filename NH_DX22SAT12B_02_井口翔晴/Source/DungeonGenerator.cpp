#include "DungeonGenerator.h"
#include <algorithm>
#include <climits>
#include <cstdlib>
#include <queue>


namespace
{
    // lo ~ hi の乱数
    int RandInt(std::mt19937& rng, int lo, int hi)
    {
        //std::uniform_int_distribution
        //指定された範囲内の整数を等確率で生成するための離散一様分布
        return std::uniform_int_distribution<int>(lo, hi)(rng);
    }

    // 部屋aとbが、paddingを含めて重なっているかどうか
    // padding = 1 なら間に壁が1タイル以上ない場合「重なっている」になる
    bool Overlaps(const Room& a, const Room&b,int padding)
    { 
        return
            a.x - padding < b.x + b.width &&
            b.x - padding < a.x + a.width &&
            a.y - padding < b.y + b.height &&
            b.y - padding < a.y + a.height;
    }
}

namespace Carve
{
	// (x,y)を左下の角にして、width * widthの正方形を掘る
    void CarveSquare(DungeonMap& map, int x, int y, int width)
    {
        for(int dy = 0; dy < width; ++dy)
        {
            for(int dx = 0; dx < width; ++dx)
            {
				const int tx = x + dx;
                const int ty = y + dy;

                if (!map.InBounds(tx, ty))   continue;
                if (tx < 1 ||
                    ty < 1 || 
                    tx >= map.GetWidth() - 1 || 
                    ty >= map.GetHeight() - 1) continue;

				map.Set(tx, ty, TileType::Floor);

            }
		}
    }

	// 高さyで、x座標aXからbXまでの通路を横に掘る
    void CarveHorizontal(DungeonMap& map, int aX, int bX, int y,int width)
    {
		const int minX = std::min(aX, bX);
        const int maxX = std::max(aX, bX);

        for(int x = minX; x <= maxX; ++x)
        {
            CarveSquare(map, x, y, width);
		}
    }

	// xの位置で、y座標aYからbYまでの通路を縦に掘る
    void CarveVertical(DungeonMap& map, int aY, int bY, int x,int width)
    {
        const int minY = std::min(aY, bY);
        const int maxY = std::max(aY, bY);

        for(int y = minY; y <= maxY; ++y)
        {
            CarveSquare(map, x, y, width);
        }
	}
}

DungeonMap DungeonGenerator::Generate(const DungeonParams& params, unsigned int seed)
{
    constexpr int MAX_TRIES = 20;

    for (int i = 0; i < MAX_TRIES; ++i)
    {
        DungeonMap map;
        
        if (TryGenerate(params, seed + i, map))
        {
            return map;
		}
    }

	return MakeFallBack(params);
}

bool DungeonGenerator::TryGenerate(const DungeonParams& params, unsigned int seed, DungeonMap& out)
{
	out = DungeonMap(params.width, params.height);
	std::mt19937 rng(seed);

    PlaceRooms(out, params, rng);
	if (out.rooms.size() < 2) return false;

	ConnectRooms(out, params, rng);
    PlaceStartAndStairs(out);
	return Validate(out);
}

bool DungeonGenerator::Validate(const DungeonMap& map)
{
	const int width = map.GetWidth();
	const int height = map.GetHeight();

	// 外周が壁かどうか
    for (int x = 0; x < width; ++x)
    {
        if (map.IsFloor(x, 0)) return false;
        if (map.IsFloor(x, height - 1)) return false;
	}

    for (int y = 0; y < height; ++y)
    {
        if (map.IsFloor(0, y)) return false;
        if (map.IsFloor(width - 1, y)) return false;
	}

    // 部屋が二つ以上
	if (map.rooms.size() < 2) return false;

    // スタートと階段が床で、同じ場所に存在しない
	if (!map.IsFloor(map.startX, map.startY)) return false;
	if (!map.IsFloor(map.stairsX, map.stairsY)) return false;
    if (map.startX == map.stairsX &&
		map.startY == map.stairsY) return false;

    // スタートから全ての床に到達できるかどうか
	const std::vector<int> dist = CalcDistances(map, map.startX, map.startY);

	// 全ての床を調べて、distが-1のものがあれば失敗
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            if (map.IsFloor(x, y) && dist[y * width + x] < 0)
            {
                return false;
			}
        }
    }

	return true;
}

std::vector<int> DungeonGenerator::CalcDistances(const DungeonMap& map, int sx, int sy)
{
    const int width = map.GetWidth();
    std::vector<int> dist(static_cast<size_t>(width) * map.GetHeight(), -1);

    // スタートが床でない場合は計算しない
    if (!map.IsFloor(sx, sy)) return dist;

    std::queue<int> open;
    dist[sy * width + sx] = 0;
    open.push(sy * width + sx);

    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };

    while (!open.empty())
    {
        const int current = open.front();
        open.pop();

        const int cX = current % width;
        const int cY = current / width;

        for (int i = 0; i < 4; ++i)
        {
            const int nX = cX + dx[i];
            const int nY = cY + dy[i];
            if (!map.InBounds(nX, nY)) continue;
            if (!map.IsFloor(nX, nY)) continue;
			if (dist[nY * width + nX] != -1) continue;

            dist[nY * width + nX] = dist[current] + 1;

            open.push(nY * width + nX);
        }
    }

    return dist;
}

void DungeonGenerator::PlaceRooms(DungeonMap& map, const DungeonParams& params, std::mt19937 &rng)
{
    for (int Attempts = 0; Attempts < params.roomAttempts; ++Attempts)
    {
        Room room;
        //width,heightをRandIntでランダムに決める
        room.width = RandInt(
            rng,
            params.minRoomWidth,
            params.maxRoomWidth);

        room.height = RandInt(
            rng,
            params.minRoomHeight,
            params.maxRoomHeight);

        //x,yを決める
        //上限1未満の場合飛ばす
        const int maxX = map.GetWidth() - room.width - 1;
        const int maxY = map.GetHeight() - room.height - 1;
        if (maxX < 1 || maxY < 1) continue;

        room.x = RandInt(rng, 1, maxX);
        room.y = RandInt(rng, 1, maxY);


        
        //Overlapで全部屋と重なっているか確認する
        bool overlap = false;
        for (const auto& other : map.rooms)
        {
            if (Overlaps(room, other, params.roomPadding))
            {
                overlap = true;
                break;          // 1つでも重なる場合は残りは調べない
            }
        }
        if (overlap) continue; //次の施行へ

        // 部屋を追加する
        map.FillRect(
            room.x,
            room.y,
            room.width,
            room.height, 
            TileType::Floor);
        map.rooms.push_back(room);  // 試行で比べる相手に追加する

    }
}

void DungeonGenerator::ConnectRooms(DungeonMap& map, const DungeonParams& params, std::mt19937& rng)
{
	const int roomCount = static_cast<int>(map.rooms.size());
    // 全ての部屋がつながるまで通路を掘る
    std::vector<bool> connected(map.rooms.size(), false);
    connected[0] = true;
    
    for (int count = 1; count < roomCount; ++count)
    {
		// 接続済みの部屋と未接続の部屋の組み合わせの中で、最も近い部屋同士を接続する
        int bestA = -1;
		int bestB = -1;
        int bestDist = INT_MAX;

        for (int a = 0; a < roomCount; ++a)
        {
            // Aは接続済みの部屋のみ
			if (!connected[a]) continue;

            for(int b = 0; b < roomCount; ++b)
            {
                // Bは未接続の部屋のみ
                if (connected[b]) continue;
                
				// 部屋の中心同士の距離を計算する
                const int dist = 
                    std::abs(map.rooms[a].CenterX() - map.rooms[b].CenterX()) + 
					std::abs(map.rooms[a].CenterY() - map.rooms[b].CenterY());

                if(dist < bestDist)
                {
                    bestDist = dist;
                    bestA = a;
                    bestB = b;
				}
			}
        }

        // 見つけた組に通路を掘り、bを接続済みの部屋にする
		const Room& roomA = map.rooms[bestA];
		const Room& roomB = map.rooms[bestB];
        CarveCorridor(
            map,
            roomA.CenterX(), roomA.CenterY(),
            roomB.CenterX(), roomB.CenterY(),
			params.corridorWidth,
			rng);
		connected[bestB] = true;
    }

    // 全ての部屋がつながった後に、輪を作るための通路を追加する
    for (int i = 0; i < params.extraCorridors; ++i)
    {
		const int a = RandInt(rng, 0, roomCount - 1);
		const int b = RandInt(rng, 0, roomCount - 1);
		if (a == b) continue; // 同じ部屋はスキップ 

        CarveCorridor(
            map,
            map.rooms[a].CenterX(), map.rooms[a].CenterY(),
            map.rooms[b].CenterX(), map.rooms[b].CenterY(),
            params.corridorWidth,
            rng);
    }
}

void DungeonGenerator::CarveCorridor(DungeonMap& map, int x1, int y1, int x2, int y2, int width, std::mt19937& rng)
{
    if(RandInt(rng,0,1) == 0)
    {
        Carve::CarveHorizontal(map, x1, x2, y1, width);
        Carve::CarveVertical(map, y1, y2, x2, width);
    }
    else
    {
        Carve::CarveVertical(map, y1, y2, x1, width);
        Carve::CarveHorizontal(map, x1, x2, y2, width);
	}
}

void DungeonGenerator::PlaceStartAndStairs(DungeonMap& map)
{
	map.startX = map.rooms[0].CenterX();
	map.startY = map.rooms[0].CenterY();

	const std::vector<int> dist = CalcDistances(map, map.startX, map.startY);

	int bestDist = -1;
    for (size_t i = 1; i < map.rooms.size(); ++i)
    {
		const int cX = map.rooms[i].CenterX();
        const int cY = map.rooms[i].CenterY();
        const int d = dist[cY * map.GetWidth() + cX];

        if (d > bestDist)
        {
            bestDist = d;
            map.stairsX = cX;
            map.stairsY = cY;
		}
    }
}

DungeonMap DungeonGenerator::MakeFallBack(const DungeonParams& params)
{
	DungeonMap map(params.width, params.height);

    // 部屋を2つ固定の位置に配置
    Room a;
    a.x = 2;
    a.y = 2;
	a.width = 6;
	a.height = 5;

	Room b;
	b.x = params.width - 9;
	b.y = params.height - 8;
	b.width = 6;
	b.height = 5;
    
    // aとbを床にする
	map.FillRect(a.x, a.y, a.width, a.height, TileType::Floor);
	map.FillRect(b.x, b.y, b.width, b.height, TileType::Floor);

    // aとbをroomに追加する
	map.rooms.push_back(a);
	map.rooms.push_back(b);

	// aの中心からbの中心まで通路を掘る
	Carve::CarveHorizontal(map, a.CenterX(), b.CenterX(), a.CenterY(), params.corridorWidth);
	Carve::CarveVertical(map, a.CenterY(), b.CenterY(), b.CenterX(), params.corridorWidth);

	// スタートと階段を配置する
	map.startX = a.CenterX();
	map.startY = a.CenterY();
	map.stairsX = b.CenterX();
	map.stairsY = b.CenterY();

    return map;
}
