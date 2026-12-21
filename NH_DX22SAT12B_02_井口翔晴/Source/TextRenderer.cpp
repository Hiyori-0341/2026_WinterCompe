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
	if (!m_initialized) return;
	if (!m_textLayout.Calculate(
			text, 
			m_glyphCache, 
			m_fontName, 
			m_fontSize))
		return;

	const std::vector<LayoutGlyph>& glyphs = m_textLayout.GetGlyphs();
	const size_t count = (std::min)(glyphs.size(), visibleCount);

	for(size_t i = 0; i < count; ++i)
	{
		const LayoutGlyph& lg = glyphs[i];
		if (lg.glyph.page < 0) continue;	// ‹ó”’‚È‚Ç‰æ‘œ‚ª‚È‚¢•¶Žš‚Í•`‰æ‚µ‚È‚¢
		
		const float px = std::floor(x + lg.position.x + 0.5f);
		const float py = std::floor(y + lg.position.y + 0.5f);

		m_textBuffer.AddGlyph(
			lg.glyph.page,
			px, py,
			lg.glyph.size.x, lg.glyph.size.y,
			lg.glyph.uvMin, lg.glyph.uvMax,
			color);
	}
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

	// •¶Žš•`‰æ—p‚Ìó‘Ô‚ÉØ‚è‘Ö‚¦‚é
	SetDepthTest(false);
	SetBlendMode(BLEND_ALPHA);

	m_textShader.Bind();

	for (int i = 0; i < m_textBuffer.GetBatchCount(); ++i)
	{
		m_textShader.SetTexture(
			m_glyphCache.GetPageTexture(m_textBuffer.GetBatchPage(i)));

		m_textBuffer.Draw(i);
	}

	// 3D•`‰æ‚Ìó‘Ô‚Ö–ß‚·(Draw()‚ÌŠù’è’l‚É‡‚í‚¹‚é)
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