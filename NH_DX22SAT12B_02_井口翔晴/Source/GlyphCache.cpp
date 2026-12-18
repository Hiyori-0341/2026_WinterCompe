#include "GlyphCache.h"
#include <algorithm>
#include <cstring>
#include <Windows.h>

GlyphCache::GlyphCache()
{
}

GlyphCache::~GlyphCache()
{
	Clear();
}

void GlyphCache::Clear()
{
	m_glyphMap.clear();
	m_fontIDs.clear();
	m_pages.clear();
}

uint16_t GlyphCache::GetFontID(const std::string& fontName)
{
	auto it = m_fontIDs.find(fontName);
	if (it != m_fontIDs.end()) return it->second;

	uint16_t id = static_cast<uint16_t>(m_fontIDs.size());
	m_fontIDs[fontName] = id;
	return id;
}

uint64_t GlyphCache::MakeKey(uint16_t fontId, uint16_t pixelSize, uint32_t glyphIndex)
{
	return (static_cast<uint64_t>(fontId) << 48)
		| (static_cast<uint64_t>(pixelSize) << 32)
		| static_cast<uint64_t>(glyphIndex);
}

bool GlyphCache::GetGlyph(const std::string& fontName, int pixelSize, uint32_t codepoint, GlyphData& result)
{
	FT_Face face = FontManager::Instance().GetFace(fontName);
	if (!face) return false;
	if (pixelSize <= 0 || pixelSize > 0xFFFF) return false;

	// 文字コード → グリフ番号(見つからない場合は0=豆腐になる)
	FT_UInt glyphIndex = FT_Get_Char_Index(face, codepoint);
	uint64_t key = MakeKey(GetFontID(fontName), static_cast<uint16_t>(pixelSize), glyphIndex);

	// キャッシュにあればそれを返す
	auto it = m_glyphMap.find(key);
	if (it != m_glyphMap.end())
	{
		result = it->second;
		return true;
	}

	// ここからFreeTypeで生成する
	if (FT_Set_Pixel_Sizes(face, 0, pixelSize) != 0) return false;
	if (FT_Load_Glyph(face, glyphIndex, FT_LOAD_RENDER) != 0) return false;

	FT_GlyphSlot slot = face->glyph;
	const FT_Bitmap& bmp = slot->bitmap;
	const int w = static_cast<int>(bmp.width);
	const int h = static_cast<int>(bmp.rows);

	GlyphData data = {};
	data.size = DirectX::XMFLOAT2(static_cast<float>(w), static_cast<float>(h));
	data.bearing = DirectX::XMFLOAT2(static_cast<float>(slot->bitmap_left), static_cast<float>(slot->bitmap_top));
	data.advance = static_cast<float>(slot->advance.x) / 64.0f; // 26.6固定小数点
	data.page = -1;

	// 画像がある文字だけアトラスに書き込む(空白は画像なし)
	if (w > 0 && h > 0)
	{
		if (bmp.pixel_mode != FT_PIXEL_MODE_GRAY) return false;

		int page = 0, x = 0, y = 0;
		if (!AllocateRegion(w, h, page, x, y)) return false;

		// FreeTypeのpitchは幅と一致しないことがあるので、詰め直してから転送する
		std::vector<uint8_t> pixels(static_cast<size_t>(w) * h);
		for (int row = 0; row < h; ++row)
		{
			std::memcpy(&pixels[static_cast<size_t>(row) * w],
				bmp.buffer + static_cast<size_t>(row) * bmp.pitch,
				w);
		}
		m_pages[page]->texture.UpdateRegion(x, y, w, h, pixels.data(), w);

		const float inv = 1.0f / static_cast<float>(ATLAS_SIZE);
		data.uvMin = DirectX::XMFLOAT2(x * inv, y * inv);
		data.uvMax = DirectX::XMFLOAT2((x + w) * inv, (y + h) * inv);
		data.page = page;
	}

	m_glyphMap[key] = data;
	result = data;
	return true;
}

bool GlyphCache::AllocateRegion(int width, int height, int& page, int& x, int& y)
{
	const int w = width + PADDING;
	const int h = height + PADDING;
	if (w > ATLAS_SIZE || h > ATLAS_SIZE) return false;

	// 既存のページに空きがあるか探す
	for (size_t i = 0; i < m_pages.size(); ++i)
	{
		if (TryPack(*m_pages[i], w, h, x, y))
		{
			page = static_cast<int>(i);
			return true;
		}
	}

	// 空きがなければ新しいページを追加する
	std::unique_ptr<Page> newPage(new Page());
	std::vector<uint8_t> zero(static_cast<size_t>(ATLAS_SIZE) * ATLAS_SIZE, 0);
	if (FAILED(newPage->texture.Create(DXGI_FORMAT_R8_UNORM, ATLAS_SIZE, ATLAS_SIZE, zero.data())))
	{
		OutputDebugStringA("GlyphCache: atlas creation failed.\n");
		return false;
	}
	if (!TryPack(*newPage, w, h, x, y)) return false;

	m_pages.push_back(std::move(newPage));
	page = static_cast<int>(m_pages.size()) - 1;
	return true;
}

// 左から右へ並べ、行が埋まったら次の段へ進める簡易的な詰め方
bool GlyphCache::TryPack(Page& page, int width, int height, int& x, int& y)
{
	if (page.cursorX + width > ATLAS_SIZE)
	{
		page.cursorX = 0;
		page.cursorY += page.rowHeight;
		page.rowHeight = 0;
	}
	if (page.cursorY + height > ATLAS_SIZE) return false;

	x = page.cursorX;
	y = page.cursorY;
	page.cursorX += width;
	page.rowHeight = std::max(page.rowHeight, height);
	return true;
}

Texture* GlyphCache::GetPageTexture(int page) const
{
	if (page < 0 || page >= static_cast<int>(m_pages.size())) return nullptr;
	return &m_pages[page]->texture;
}

int GlyphCache::GetPageCount() const
{
	return static_cast<int>(m_pages.size());
}

size_t GlyphCache::GetCachedCount() const
{
	return m_glyphMap.size();
}

bool GlyphCache::GetLineMertics(const std::string& fontName, int pixelSize, float& ascent, float& lineHeight)
{
	FT_Face face = FontManager::Instance().GetFace(fontName);
	if (!face) return false;
	if (FT_Set_Pixel_Sizes(face, 0, pixelSize) != 0) return false;

	ascent = static_cast<float>(face->size->metrics.ascender) / 64.0f;
	lineHeight = static_cast<float>(face->size->metrics.height) / 64.0f;
	return true;
}
