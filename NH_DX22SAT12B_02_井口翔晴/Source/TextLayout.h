#ifndef __TEXT_LAYOUT_H__
#define __TEXT_LAYOUT_H__

#include <cstdint>
#include <string>
#include <vector>
#include <DirectXMath.h>
#include "GlyphCache.h"

struct LayoutGlyph
{
	uint32_t codePoint;
	DirectX::XMFLOAT2 position;
	GlyphData glyph;
	int line;
};

// ï∂éöÇÃîzíuåvéZ
class TextLayout
{

public:
	TextLayout();

	// UTF8 Å® Unicode
	static std::vector<uint32_t> DecodeUTF8(const std::string& text);

	void SetCharacterSpacing(float spacing);
	void SetLineSpacing(float spacing);
	// 0à»â∫Ç»ÇÁê‹ÇËï‘Ç≥Ç»Ç¢
	void SetMaxWidth(float width);

	bool Calculate(const std::string& text, GlyphCache& cache,
				const std::string& fontName, int pixelSize);

	const std::vector<LayoutGlyph>& GetGlyphs() const;
	DirectX::XMFLOAT2 GetSize() const;
	float GetLineWIdth(int line) const;
	static size_t GetCountGlyphs(const std::string& text);

private:
	void EndLine(
		float& penX, 
		float& lineTop, 
		float& maxWidth,
		int& line,
		float lineAdvance);

private:
	float m_characterSpacing;
	float m_lineSpacing;
	float m_maxWidth;

	std::vector<LayoutGlyph> m_glyphs;
	DirectX::XMFLOAT2 m_size;

	std::vector<float> m_lineWidths;
};

#endif
