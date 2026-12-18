#include "TextBuffer.h"
#include <cstdint>
#include <cstring>

TextBuffer::TextBuffer()
	: m_pVB(nullptr)
	, m_pIB(nullptr)
{
}

TextBuffer::~TextBuffer()
{
	UnInit();
}

bool TextBuffer::Init()
{
	if (m_pVB) return true;

	ID3D11Device* pDevice = GetDevice();


	D3D11_BUFFER_DESC vbDesc = {};
	vbDesc.ByteWidth = sizeof(TextVertex) * MAX_GLYPH * 4; // 1文字につき4頂点
	vbDesc.Usage = D3D11_USAGE_DYNAMIC;
	vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	if(FAILED(pDevice->CreateBuffer(&vbDesc, nullptr, &m_pVB)))
	{
		OutputDebugStringA("TextBuffer::Init() CreateBuffer VertexBuffer Failed\n");
		return false;
	}

	std::vector<uint16_t> indices(MAX_GLYPH * 6); // 1文字につき6インデックス
	for(UINT i = 0;i < MAX_GLYPH; ++i)
	{
		uint16_t base = static_cast<uint16_t>(i * 4);
		indices[i * 6 + 0] = base + 0;
		indices[i * 6 + 1] = base + 1;
		indices[i * 6 + 2] = base + 2;
		indices[i * 6 + 3] = base + 2;
		indices[i * 6 + 4] = base + 1;
		indices[i * 6 + 5] = base + 3;
	}

	D3D11_BUFFER_DESC ibDesc = {};
	ibDesc.ByteWidth = static_cast<UINT>(sizeof(uint16_t)) * indices.size();
	ibDesc.Usage = D3D11_USAGE_IMMUTABLE;
	ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	D3D11_SUBRESOURCE_DATA ibData = {};
	ibData.pSysMem = indices.data();
	if(FAILED(pDevice->CreateBuffer(&ibDesc, &ibData, &m_pIB)))
	{
		OutputDebugStringA("TextBuffer::Init() CreateBuffer IndexBuffer Failed\n");
		return false;
	}

	return true;
}

void TextBuffer::UnInit()
{
	SAFE_RELEASE(m_pVB);
	SAFE_RELEASE(m_pIB);
	m_pageVertices.clear();
	m_batches.clear();
}

void TextBuffer::AddGlyph(
	int page, float x, float y, float w, float h,
	const DirectX::XMFLOAT2& uvMin, const DirectX::XMFLOAT2 uvMax, 
	const DirectX::XMFLOAT4& color)
{
	if (page < 0) return;
	if(page >= static_cast<int>(m_pageVertices.size()))
	{
		m_pageVertices.resize(page + 1);
	}
	std::vector<TextVertex>& vertices = m_pageVertices[page];

	auto push = [&](float px, float py, float u, float v)
	{
		TextVertex vtx;
		vtx.pos = DirectX::XMFLOAT2(px, py);
		vtx.uv = DirectX::XMFLOAT2(u, v);
		vtx.color = color;
		vertices.push_back(vtx);
	};

	// 左上、右上、左下、右下の順で頂点を追加
	push(x,     y,     uvMin.x, uvMin.y); // 左上
	push(x + w, y,     uvMax.x, uvMin.y); // 右上
	push(x,     y + h, uvMin.x, uvMax.y); // 左下
	push(x + w, y + h, uvMax.x, uvMax.y); // 右下

}

int TextBuffer::GetBatchCount() const
{
	return static_cast<int>(m_batches.size());
}

int TextBuffer::GetBatchPage(int batch) const
{
	if (batch < 0 || batch >= static_cast<int>(m_batches.size())) return -1;

	return m_batches[batch].page;
}

void TextBuffer::Draw(int batch)
{
	if(batch < 0 || batch >= static_cast<int>(m_batches.size())) return;
	if (!m_pVB || !m_pIB) return;

	ID3D11DeviceContext* pContext = GetContext();
	UINT stride = sizeof(TextVertex);
	UINT offset = 0;
	pContext->IASetVertexBuffers(0, 1, &m_pVB, &stride, &offset);
	pContext->IASetIndexBuffer(m_pIB, DXGI_FORMAT_R16_UINT, 0);
	pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	const Batch& b = m_batches[batch];
	pContext->DrawIndexed(b.indexCount, b.startIndex, 0);
}

void TextBuffer::Clear()
{
	for (auto& v : m_pageVertices) v.clear();
	m_batches.clear();
}

void TextBuffer::Update()
{
	m_batches.clear();
	if (!m_pVB) return;

	// ページ順に頂点を1本の配列に纏める
	std::vector<TextVertex> all;
	UINT totalGlyphs = 0;

	for(size_t page = 0; page < m_pageVertices.size(); ++page)
	{
		const std::vector<TextVertex>& vertices = m_pageVertices[page];
		UINT glyphs = static_cast<UINT>(vertices.size() / 4);
		if (totalGlyphs + glyphs > MAX_GLYPH)
			glyphs = MAX_GLYPH - totalGlyphs;
		if (glyphs == 0) continue;

		Batch batch;
		batch.page = static_cast<int>(page);
		batch.startIndex = totalGlyphs * 6; // 1文字につき6インデックス
		batch.indexCount = glyphs * 6;
		m_batches.push_back(batch);

		all.insert(all.end(), vertices.begin(), vertices.begin() + glyphs * 4);
		totalGlyphs += glyphs;
	}
	if (all.empty())	return;

	D3D11_MAPPED_SUBRESOURCE mapped = {};
	if (SUCCEEDED(GetContext()->Map(m_pVB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
	{
		std::memcpy(mapped.pData, all.data(), sizeof(TextVertex) * all.size());
		GetContext()->Unmap(m_pVB, 0);
	}
}