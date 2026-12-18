#ifndef __GLYPH_CACHE_H__
#define __GLYPH_CACHE_H__

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <DirectXMath.h>
#include "Texture.h"
#include "FontManager.h"

struct GlyphData
{
	// 文字画像の大きさ
	DirectX::XMFLOAT2 size;
	// ベースラインからの位置 yは上向きが正方向
	DirectX::XMFLOAT2 bearing;
	// 次の文字までの送り幅
	float advance;
	// アトラス上のUV(左上)座標
	DirectX::XMFLOAT2 uvMin;
	// アトラス上のUV(右下)座標
	DirectX::XMFLOAT2 uvMax;
	// 使用しているアトラスのページ番号
	// 画像が無い文字は-1
	int page;
};

// 文字画像の生成とアトラスの管理
class GlyphCache
{
public:
	static const int ATLAS_SIZE = 1024; // アトラスのサイズ
	static const int PADDING = 1;

public:
	GlyphCache();
	~GlyphCache();

	// 文字の取得、未登録の場合FreeTypeでレンダリングしてアトラスに登録する
	bool GetGlyph(
		const std::string& fontName,
		int pixelSize,
		uint32_t codepoint,
		GlyphData& result);

	Texture* GetPageTexture(int page) const;
	int GetPageCount() const;
	size_t GetCachedCount() const;

	// 行の高さとベースライン位置を取得する
	bool GetLineMertics(
		const std::string& fontName,
		int pixelSize, 
		float& ascent, 
		float& lineHeight);

	// すべて破棄する
	void Clear();

private:
	struct Page
	{
		Texture texture;
		int cursorX = 0;
		int cursorY = 0;
		int rowHeight = 0;
	};

private:
	uint16_t GetFontID(const std::string& fontName);
	static uint64_t MakeKey(
		uint16_t fontID, 
		uint16_t pixelSize,
		uint32_t glyphIndex);

	bool AllocateRegion(
		int width,
		int height,
		int& page,
		int& x,
		int& y);
	bool TryPack(
		Page& page,
		int width,
		int height,
		int& x,
		int& y);

private:
	std::unordered_map<uint64_t, GlyphData> m_glyphMap;
	std::unordered_map<std::string, uint16_t> m_fontIDs;
	std::vector<std::unique_ptr<Page>> m_pages;
};

#endif __GLYPH_CACHE_H__