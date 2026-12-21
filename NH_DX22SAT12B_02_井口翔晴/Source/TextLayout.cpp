#include "TextLayout.h"
#include <algorithm>

TextLayout::TextLayout()
	: m_characterSpacing(0.0f)
	, m_lineSpacing(0.0f)
	, m_maxWidth(0.0f)
	, m_size(0.0f, 0.0f)
{
}

std::vector<uint32_t> TextLayout::DecodeUTF8(const std::string& s)
{
	std::vector<uint32_t> out;
	const size_t n = s.size();
	size_t i = 0;

	while (i < n)
	{
		const unsigned char c = static_cast<unsigned char>(s[i]);
		uint32_t cp = 0;
		size_t len = 0;

		if (c < 0x80) { cp = c;		 len = 1; }
		else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; len = 2; }
		else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; len = 3; }
		else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; len = 4; }
		else { out.push_back(0xFFFD); ++i; continue; }	// 不正なバイト

		if (i + len > n) { out.push_back(0xFFFD); break; }	// 末尾が途切れている

		bool ok = true;
		for (size_t k = 1; k < len; ++k)
		{
			const unsigned char cc = static_cast<unsigned char>(s[i + k]);
			if ((cc & 0xC0) != 0x80) { ok = false; break; }
			cp = (cp << 6) | (cc & 0x3F);
		}
		if (!ok) { out.push_back(0xFFFD); ++i; continue; }

		out.push_back(cp);
		i += len;
	}
	return out;
}

void TextLayout::SetCharacterSpacing(float spacing)
{
	m_characterSpacing = spacing;
}

void TextLayout::SetLineSpacing(float spacing)
{
	m_lineSpacing = spacing;
}

void TextLayout::SetMaxWidth(float width)
{
	m_maxWidth = width;
}

bool TextLayout::Calculate(const std::string& text, GlyphCache& cache, const std::string& fontName, int pixelSize)
{
	m_glyphs.clear();
	m_size = DirectX::XMFLOAT2(0.0f, 0.0f);

	float ascent = 0.0f;
	float lineHeight = 0.0f;
	if(!cache.GetLineMertics(fontName, pixelSize, ascent, lineHeight))
		return false;

	const std::vector<uint32_t> codePoints = DecodeUTF8(text);

	float penX = 0.0f;
	float lineTop = 0.0f;
	float maxWidth = 0.0f;

	for (uint32_t cp : codePoints)
	{
		if (cp == '\r')	continue; // CRは無視する

		LayoutGlyph lg = {};
		lg.codePoint = cp;
		lg.glyph.page = -1;

		if (cp == '\n')
		{
			lg.position = DirectX::XMFLOAT2(penX, lineTop);
			m_glyphs.push_back(lg);

			maxWidth = (std::max)(maxWidth, penX);
			penX = 0.0f;
			lineTop += lineHeight + m_lineSpacing;
			continue;
		}

		GlyphData g = {};
		g.page = -1;
		if (!cache.GetGlyph(fontName, pixelSize, cp, g))
		{
			g = GlyphData(); // 空白のような扱いにする
			g.page = -1;
		}

		// 折り返し判定
		if (m_maxWidth > 0.0f && penX > 0.0f && penX + g.advance > m_maxWidth)
		{
			maxWidth = (std::max)(maxWidth, penX);
			penX = 0.0f;
			lineTop += lineHeight + m_lineSpacing;
		}

		const float baseLine = lineTop + ascent;
		lg.glyph = g;
		lg.position = 
			DirectX::XMFLOAT2(
				penX + g.bearing.x ,
				baseLine - g.bearing.y);
		m_glyphs.push_back(lg);

		penX += g.advance + m_characterSpacing;
	}

	maxWidth = (std::max)(maxWidth, penX);
	m_size = DirectX::XMFLOAT2(maxWidth, lineTop + lineHeight);
	return true;
}

const std::vector<LayoutGlyph>& TextLayout::GetGlyphs() const
{
	return m_glyphs;
}

DirectX::XMFLOAT2 TextLayout::GetSize() const
{
	return m_size;
}

size_t TextLayout::GetCountGlyphs(const std::string& text)
{
	size_t count = 0;
	for(uint32_t cp : DecodeUTF8(text))
	{
		if (cp != '\r') ++count;
	}
	return count;
}
