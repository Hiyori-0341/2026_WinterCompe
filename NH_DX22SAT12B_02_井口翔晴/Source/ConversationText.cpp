#include "ConversationText.h"
#include "TextLayout.h"
#include "TextRenderer.h"

ConversationText::ConversationText()
	: m_visibleCount(0)
	, m_totalCount(0)
	, m_timer(0.0f)
	, m_secondPerCharacter(0.05f)
	, m_isFinished(false)
{
}

void ConversationText::SetText(const std::string& text)
{
	m_text = text;
	m_visibleCount = 0;
	m_totalCount = TextLayout::GetCountGlyphs(text);
	m_timer = 0.0f;
	m_isFinished = (m_totalCount == 0);
}

void ConversationText::SetSpeed(float secondPerCharacter)
{
	m_secondPerCharacter = secondPerCharacter;
}

void ConversationText::Update(float deltaTime)
{
	if (m_isFinished)	return;

	// ë¨Ç≥Ç™0à»â∫ÇÃèÍçáÇÕëSï∂Çï\é¶Ç∑ÇÈ
	if (m_secondPerCharacter <= 0.0f)
	{
		ShowAll();
		return;
	}

	m_timer += deltaTime;

	while(m_timer >= m_secondPerCharacter && m_visibleCount < m_totalCount)
	{
		m_timer -= m_secondPerCharacter;
		m_visibleCount++;
	}

	if(m_visibleCount >= m_totalCount)
	{
		ShowAll();
	}
}

void ConversationText::ShowAll()
{
	m_visibleCount = m_totalCount;
	m_timer = 0.0f;
	m_isFinished = true;
}

bool ConversationText::IsFinished() const
{
	return m_isFinished;
}

size_t ConversationText::GetVisibleCount() const
{
	return m_visibleCount;
}

size_t ConversationText::GetTotalCount() const
{
	return m_totalCount;
}

void ConversationText::Draw(float x, float y, const DirectX::XMFLOAT4& color) const
{
	TextRenderer& renderer = TextRenderer::Instance();
	renderer.DrawString(m_text, x, y, color, m_visibleCount);
}

void ConversationText::Draw(float x, float y, const TextStyle& style) const
{
	TextRenderer& renderer = TextRenderer::Instance();
	renderer.DrawString(m_text, x, y, style, m_visibleCount);
}
