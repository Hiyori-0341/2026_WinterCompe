#include "MenuRenderer.h"
#include "Defines.h"
#include "TextRenderer.h"
#include "TextStyle.h"

bool MenuRenderer::IsReady() const
{
    return m_isReady;
}

bool MenuRenderer::Init()
{
	// ä˘Ç…èâä˙âªçœÇ›Ç»ÇÁâΩÇ‡ÇµÇ»Ç¢
	if (m_isReady) return true;

	const unsigned int white = 0xffffffffu;

	m_isReady = SUCCEEDED(m_white.Create(
		DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &white));

	return m_isReady;
}

void MenuRenderer::BeginWindow()
{

	TextRenderer::Instance().Flush();
}

void MenuRenderer::EndWindow()
{
	TextRenderer::Instance().Flush();
}

void MenuRenderer::DrawPanel(const MenuRect& rect)
{
	constexpr float BORDER = 2.0f;
	DrawRect(rect, { 0.12f,0.12f,0.12f,1.0f });
	DrawRect({
		rect.x + BORDER,
		rect.y + BORDER,
		rect.width - BORDER * 2.0f,
		rect.height - BORDER * 2.0f
		}, { 1.0f, 1.0f, 1.0f, 1.0f });
}

void MenuRenderer::DrawCursor(const MenuRect& rect)
{
	constexpr float BORDER = 2.0f;
	DrawRect(rect, { 0.05f, 0.05f, 0.05f, 1.0f });
	DrawRect({
		rect.x + BORDER,
		rect.y + BORDER,
		rect.width - BORDER * 2.0f,
		rect.height - BORDER * 2.0f
		}, { 1.0f, 1.0f, 1.0f, 1.0f });
}

void MenuRenderer::DrawLabel(const std::string& label, const DirectX::XMFLOAT2& pos, int fontSize)
{
	if (!m_isReady) return;

	auto& text = TextRenderer::Instance();
	const int previousSize = text.GetFontSize();
	text.SetFontSize(fontSize);
	text.SetCharacterSpacing(0.0f);
	text.SetLineSpacing(0.0f);
	text.SetMaxWidth(0.0f);

	TextStyle style;
	style.color = { 0.05f, 0.05f, 0.05f, 1.0f };
	style.align = TextAlign::Left;
	style.enableShadow = false;

	text.DrawString(label, pos.x, pos.y, style);
	text.SetFontSize(previousSize);
}

void MenuRenderer::DrawRect(const MenuRect& rect, const DirectX::XMFLOAT4& color)
{
	if (!m_isReady ||
		rect.width <= 0.0f ||
		rect.height <= 0.0f) 
		return;

	const DirectX::XMFLOAT2 center {
		rect.x + rect.width * 0.5f - SCREEN_WIDTH * 0.5f,
		SCREEN_HEIGHT * 0.5f - rect.y - rect.height * 0.5f
	};

	m_quad.DrawSprite(
		m_white,
		center,
		{ rect.width, rect.height },
		color);
}
