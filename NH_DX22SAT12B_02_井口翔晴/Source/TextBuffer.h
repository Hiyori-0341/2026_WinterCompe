#ifndef __TEXT_BUFFER_H_
#define __TEXT_BUFFER_H_

#include "DirectX.h"
#include <DirectXMath.h>
#include <vector>

// 文字1頂点分の情報
struct TextVertex
{
	DirectX::XMFLOAT2 pos;
	DirectX::XMFLOAT2 uv;
	DirectX::XMFLOAT4 color;
};

// 文字の頂点をまとめてGPUに送る
class TextBuffer
{
public:
	static const UINT MAX_GLYPH = 4096;	// 最大文字数

public:
	TextBuffer();
	~TextBuffer();

	bool Init();
	void UnInit();

	void Clear();

	// 文字の四角形を追加する(x,yは左上、w,hは大きさ)
	void AddGlyph(int page, float x, float y, float w, float h,
		const DirectX::XMFLOAT2& uvMin, const DirectX::XMFLOAT2 uvMax,
		const DirectX::XMFLOAT4& color);

	void Update();

	int GetBatchCount() const;
	int GetBatchPage(int batch) const;
	void Draw(int batch);

private:
	TextBuffer(const TextBuffer&) = delete;
	TextBuffer& operator=(const TextBuffer&) = delete;

	struct Batch
	{
		int page;
		UINT startIndex;
		UINT indexCount;
	};

private:
	ID3D11Buffer* m_pVB;
	ID3D11Buffer* m_pIB;
	std::vector<std::vector<TextVertex>> m_pageVertices;
	std::vector<Batch> m_batches;
};

#endif