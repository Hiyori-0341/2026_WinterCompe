#include "TextRenderer.h"
#include <cmath>
#include <algorithm>

TextRenderer& TextRenderer::Instance()
{
	static TextRenderer instance;
	return instance;
}

TextRenderer::TextRenderer()
	: m_initialized(false)
	, m_fontName("Default")
	, m_fontSize(32)
{
}

void TextRenderer::AddGlyphs(size_t count, float x, float y, TextAlign allign, const DirectX::XMFLOAT4& color)
{
	const std::vector<LayoutGlyph>& glyphs = m_textLayout.GetGlyphs();

	for (size_t i = 0; i < count; ++i)
	{
		const LayoutGlyph& lg = glyphs[i];
		if (lg.glyph.page < 0) continue;

		const float lineWidth = m_textLayout.GetLineWIdth(lg.line);
		float allignOffset = 0.0f;

		// ï∂éöëµÇ¶ÇÃåvéZ
		if (allign == TextAlign::Center)		allignOffset = (lineWidth * -0.5f);
		else if (allign == TextAlign::Right)	allignOffset = -lineWidth;

		const float pX = std::floor(x + lg.position.x + allignOffset + 0.5f);
		const float pY = std::floor(y + lg.position.y + 0.5f);

		m_textBuffer.AddGlyph(
			lg.glyph.page,
			pX, pY,
			lg.glyph.size.x, lg.glyph.size.y,
			lg.glyph.uvMin, lg.glyph.uvMax,
			color);
	}
}

bool TextRenderer::Init(UINT screenWidth, UINT screenHeight)
{
	if (m_initialized)			return true;

	if(!m_textShader.Init())	return false;

	m_textShader.SetScreenSize(
		static_cast<float>(screenWidth), 
		static_cast<float>(screenHeight));

	if (!m_textBuffer.Init())
	{
		m_textShader.UnInit();
		return false;
	}

	m_initialized = true;
	return true;
}

void TextRenderer::UnInit()
{
	m_textBuffer.UnInit();
	m_textShader.UnInit();
	m_glyphCache.Clear();
	m_initialized = false;
}

void TextRenderer::DrawString(
	const std::string& text, float x, float y,
	const DirectX::XMFLOAT4& color,
	size_t visibleCount)
{
	TextStyle style;
	style.color = color;
	DrawString(text, x, y, style, visibleCount);
}

void TextRenderer::DrawString(const std::string& text, float x, float y, const TextStyle& style, size_t visibleCount)
{
	if (!m_initialized) return;
	if (!m_textLayout.Calculate(
			text, 
			m_glyphCache, 
			m_fontName, 
			m_fontSize))
		return;

	const size_t count = (std::min)(visibleCount, m_textLayout.GetGlyphs().size());


	if (style.enableShadow)
	{
		DirectX::XMFLOAT4 shadowColor = style.shadowColor;
		shadowColor.w *= style.shadowColor.w; // âeÇÃÉAÉãÉtÉ@Çí≤êÆÇ∑ÇÈ
		AddGlyphs(
			count,
			x + style.shadowOffset.x,
			y + style.shadowOffset.y,
			style.align,
			shadowColor);
	}

	AddGlyphs(
		count,
		x,
		y,
		style.align,
		style.color);

}

DirectX::XMFLOAT2 TextRenderer::Measure(const std::string& text)
{
	if (!m_initialized) return DirectX::XMFLOAT2(0.0f, 0.0f);
	if (!m_textLayout.Calculate(
			text, 
			m_glyphCache, 
			m_fontName, 
			m_fontSize))
		return DirectX::XMFLOAT2(0.0f, 0.0f);

	return m_textLayout.GetSize();
}

void TextRenderer::Flush()
{
	if (!m_initialized) return;

	m_textBuffer.Update();
	if (m_textBuffer.GetBatchCount() <= 0)
	{
		m_textBuffer.Clear();
		return;
	}

	// ï∂éöï`âÊópÇÃèÛë‘Ç…êÿÇËë÷Ç¶ÇÈ
	SetDepthTest(false);
	SetBlendMode(BLEND_ALPHA);

	m_textShader.Bind();

	for (int i = 0; i < m_textBuffer.GetBatchCount(); ++i)
	{
		m_textShader.SetTexture(
			m_glyphCache.GetPageTexture(m_textBuffer.GetBatchPage(i)));

		m_textBuffer.Draw(i);
	}

	// 3Dï`âÊÇÃèÛë‘Ç÷ñﬂÇ∑(Draw()ÇÃä˘íËílÇ…çáÇÌÇπÇÈ)
	SetBlendMode(BLEND_NONE);
	SetDepthTest(true);

	m_textBuffer.Clear();
}

void TextRenderer::SetFont(const std::string& fontName)
{
	m_fontName = fontName;
}

void TextRenderer::SetFontSize(int pixelSize)
{
	m_fontSize = pixelSize;
}

void TextRenderer::SetCharacterSpacing(float spacing)
{
	m_textLayout.SetCharacterSpacing(spacing);
}

void TextRenderer::SetLineSpacing(float spacing)
{
	m_textLayout.SetLineSpacing(spacing);
}

void TextRenderer::SetMaxWidth(float width)
{
	m_textLayout.SetMaxWidth(width);
}

int TextRenderer::GetFontSize() const
{
	return m_fontSize;
}
