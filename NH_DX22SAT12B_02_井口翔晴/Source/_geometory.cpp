#include "Geometory.h"
#include <vector>
#include <cmath>

namespace
{
	// インデックスは16bit。球・円柱の頂点数でも65535に収まる
	typedef unsigned short IndexType;

	// 頂点とインデックスから、三角形リストのメッシュバッファを作る
	// 失敗した場合はnullptrを返す(Draw側でnullptrを確認している)
	MeshBuffer* CreateTriangleMesh(
		const void* pVtx, UINT vtxSize, UINT vtxCount,
		const void* pIdx, UINT idxSize, UINT idxCount)
	{
		MeshBuffer::Description desc = {};
		desc.pVtx = pVtx;
		desc.vtxSize = vtxSize;
		desc.vtxCount = vtxCount;
		desc.pIdx = pIdx;
		desc.idxSize = idxSize;
		desc.idxCount = idxCount;
		desc.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
		desc.isWrite = false;

		MeshBuffer* pMesh = new MeshBuffer();
		if (FAILED(pMesh->Create(desc)))
		{
			delete pMesh;
			return nullptr;
		}
		return pMesh;
	}

	// 三角形1つ分のインデックスを追加する
	void AddTriangle(std::vector<IndexType>& idx, int a, int b, int c)
	{
		idx.push_back(static_cast<IndexType>(a));
		idx.push_back(static_cast<IndexType>(b));
		idx.push_back(static_cast<IndexType>(c));
	}
}

// すべての図形は原点中心・直径(1辺)1の大きさで作る。
// 描画側でワールド行列の拡縮を使って大きさを決める。
// 表面は時計回り(FrontCounterClockwise = false、カリングはBACK)。

void Geometory::MakeBox()
{
	//--- 頂点の作成
	// 面ごとに4頂点を持たせ、UVを面ごとに0〜1にする。
	// 各面は外側から見て「左上→右上→右下→左下」の順に並べる。
	const Vertex vtx[] = {
		// -Z面
		{ {-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f} },
		{ { 0.5f,  0.5f, -0.5f}, {1.0f, 0.0f} },
		{ { 0.5f, -0.5f, -0.5f}, {1.0f, 1.0f} },
		{ {-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f} },
		// +Z面
		{ { 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f} },
		{ {-0.5f,  0.5f,  0.5f}, {1.0f, 0.0f} },
		{ {-0.5f, -0.5f,  0.5f}, {1.0f, 1.0f} },
		{ { 0.5f, -0.5f,  0.5f}, {0.0f, 1.0f} },
		// -X面
		{ {-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f} },
		{ {-0.5f,  0.5f, -0.5f}, {1.0f, 0.0f} },
		{ {-0.5f, -0.5f, -0.5f}, {1.0f, 1.0f} },
		{ {-0.5f, -0.5f,  0.5f}, {0.0f, 1.0f} },
		// +X面
		{ { 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f} },
		{ { 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f} },
		{ { 0.5f, -0.5f,  0.5f}, {1.0f, 1.0f} },
		{ { 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f} },
		// -Y面(下)
		{ { 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f} },
		{ {-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f} },
		{ {-0.5f, -0.5f, -0.5f}, {1.0f, 1.0f} },
		{ { 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f} },
		// +Y面(上)
		{ {-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f} },
		{ { 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f} },
		{ { 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f} },
		{ {-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f} },
	};

	//--- インデックスの作成
	// 1面を2つの三角形(0,1,2)と(0,2,3)で作る
	std::vector<IndexType> idx;
	for (int face = 0; face < 6; ++face)
	{
		const int base = face * 4;
		AddTriangle(idx, base + 0, base + 1, base + 2);
		AddTriangle(idx, base + 0, base + 2, base + 3);
	}

	// バッファの作成
	m_pBox = CreateTriangleMesh(
		vtx, sizeof(Vertex), static_cast<UINT>(sizeof(vtx) / sizeof(vtx[0])),
		idx.data(), sizeof(IndexType), static_cast<UINT>(idx.size()));
}

void Geometory::MakeCylinder()
{
	const int segments = CIRCLE_DETAIL;	// 円周の分割数
	const float radius = 0.5f;
	const float halfHeight = 0.5f;

	std::vector<Vertex> vtx;
	std::vector<IndexType> idx;

	//--- 頂点の作成
	// 天面、底面
	// 並び: [天面中心][天面の円周 x segments][底面中心][底面の円周 x segments]
	const int topCenter = 0;
	const int topRing = 1;
	const int bottomCenter = 1 + segments;
	const int bottomRing = 2 + segments;

	vtx.push_back({ {0.0f, halfHeight, 0.0f}, {0.5f, 0.5f} });
	for (int i = 0; i < segments; ++i)
	{
		const float angle = DirectX::XM_2PI * i / segments;
		const float c = std::cos(angle);
		const float s = std::sin(angle);
		// UVは円をそのまま切り抜く形にする
		vtx.push_back({ {c * radius, halfHeight, s * radius}, {0.5f + c * 0.5f, 0.5f + s * 0.5f} });
	}

	vtx.push_back({ {0.0f, -halfHeight, 0.0f}, {0.5f, 0.5f} });
	for (int i = 0; i < segments; ++i)
	{
		const float angle = DirectX::XM_2PI * i / segments;
		const float c = std::cos(angle);
		const float s = std::sin(angle);
		vtx.push_back({ {c * radius, -halfHeight, s * radius}, {0.5f + c * 0.5f, 0.5f + s * 0.5f} });
	}

	// 側面
	// 継ぎ目でUVが一周分つながるよう、始点と終点を別の頂点にする(segments + 1列)
	// 並び: 列ごとに [上][下]
	const int sideBase = 2 + segments * 2;
	for (int i = 0; i <= segments; ++i)
	{
		const float u = static_cast<float>(i) / segments;
		const float angle = DirectX::XM_2PI * u;
		const float c = std::cos(angle);
		const float s = std::sin(angle);
		vtx.push_back({ {c * radius,  halfHeight, s * radius}, {u, 0.0f} });
		vtx.push_back({ {c * radius, -halfHeight, s * radius}, {u, 1.0f} });
	}

	//--- インデックスの作成
	// 天面、底面
	for (int i = 0; i < segments; ++i)
	{
		const int next = (i + 1) % segments;
		// 天面は上から、底面は下から見て時計回りになる向き
		AddTriangle(idx, topCenter, topRing + next, topRing + i);
		AddTriangle(idx, bottomCenter, bottomRing + i, bottomRing + next);
	}

	// 側面
	for (int i = 0; i < segments; ++i)
	{
		const int top0 = sideBase + i * 2;			// 左上
		const int bottom0 = top0 + 1;				// 左下
		const int top1 = sideBase + (i + 1) * 2;	// 右上
		const int bottom1 = top1 + 1;				// 右下
		AddTriangle(idx, top0, top1, bottom1);
		AddTriangle(idx, top0, bottom1, bottom0);
	}

	//--- バッファの作成
	m_pCylinder = CreateTriangleMesh(
		vtx.data(), sizeof(Vertex), static_cast<UINT>(vtx.size()),
		idx.data(), sizeof(IndexType), static_cast<UINT>(idx.size()));
}

void Geometory::MakeSphere()
{
	const int slices = CIRCLE_DETAIL;	// 経度方向の分割数
	const int stacks = CIRCLE_DETAIL;	// 緯度方向の分割数
	const float radius = 0.5f;

	std::vector<Vertex> vtx;
	std::vector<IndexType> idx;

	//--- 頂点の作成
	// 上(+Y)の極から下の極へ、緯度の輪を順に並べる
	// 継ぎ目と極でUVが崩れないよう、各輪は slices + 1 個の頂点を持つ
	for (int stack = 0; stack <= stacks; ++stack)
	{
		const float v = static_cast<float>(stack) / stacks;
		const float phi = DirectX::XM_PI * v;	// 0:上の極 〜 PI:下の極
		const float y = std::cos(phi) * radius;
		const float ringRadius = std::sin(phi) * radius;

		for (int slice = 0; slice <= slices; ++slice)
		{
			const float u = static_cast<float>(slice) / slices;
			const float theta = DirectX::XM_2PI * u;
			vtx.push_back({
				{ std::cos(theta) * ringRadius, y, std::sin(theta) * ringRadius },
				{ u, v } });
		}
	}

	//--- インデックスの作成
	// 輪と輪の間を四角形(2つの三角形)でつなぐ
	// 極では2頂点が同じ位置になるため、つぶれる三角形は作らない
	const int ringSize = slices + 1;
	for (int stack = 0; stack < stacks; ++stack)
	{
		for (int slice = 0; slice < slices; ++slice)
		{
			const int topLeft = stack * ringSize + slice;
			const int topRight = topLeft + 1;
			const int bottomLeft = topLeft + ringSize;
			const int bottomRight = bottomLeft + 1;

			if (stack != 0)
			{
				AddTriangle(idx, topLeft, topRight, bottomRight);
			}
			if (stack != stacks - 1)
			{
				AddTriangle(idx, topLeft, bottomRight, bottomLeft);
			}
		}
	}

	// バッファの作成
	m_pSphere = CreateTriangleMesh(
		vtx.data(), sizeof(Vertex), static_cast<UINT>(vtx.size()),
		idx.data(), sizeof(IndexType), static_cast<UINT>(idx.size()));
}