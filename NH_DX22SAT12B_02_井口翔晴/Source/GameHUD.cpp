#include "GameHUD.h"
#include "Health.h"
#include "Defines.h"
#include "TextRenderer.h"
#include "TextStyle.h"
#include <string>

namespace
{
	constexpr float MARGIN = 24.0f;
	constexpr float HUD_FONT_SIZE = 24.0f;
	constexpr float HP_WIDTH = 320.0f;
	constexpr float HP_HEIGHT = 26.0f;

	constexpr float HIT_FLASH_TIME = 0.3f;
	constexpr float HIT_FLASH_ALPHA = 0.35f;

	UIGaugeStyle MakeHPStyle()
	{
		UIGaugeStyle style;
		style.size =
		{
			HP_WIDTH,
			HP_HEIGHT
		};
		
		return style;
	}

	// écÇËäÑçáÇ…âûÇ∂ÇƒÉQÅ[ÉWÇÃêFÇïœÇ¶ÇÈ
	DirectX::XMFLOAT4 HPColor(float ratio)
	{
		if (ratio > 0.5f) return { 0.25f,0.85f,0.35f,1.0f };
		if (ratio > 0.25f) return { 0.99f,0.75f,0.20f,1.0f };
		return { 0.90f,0.25f,0.20f,1.0f };
	}
}


GameHUD::GameHUD()
	: m_hpGauge(m_white, MakeHPStyle())
	, m_floor(1)
{
	const unsigned int white = 0xffffffff;
	m_white.Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &white);

	// Bottom-left, with the same 24px margin.
	m_hpGauge.SetPos({
		-SCREEN_WIDTH * 0.5f + MARGIN + HP_WIDTH * 0.5f,
		-SCREEN_HEIGHT * 0.5f + MARGIN + HP_HEIGHT * 0.5f
		});

}

void GameHUD::Update(float deltaTime, const Health& playerHealth, int floor)
{
	m_hitFlash -= deltaTime;
	if (m_hitFlash < 0.0f) m_hitFlash = 0.0f;

	m_floor = floor;

	const float ratio = playerHealth.GetRatio();
	m_hpGauge.SetFrontColor(HPColor(ratio));
	m_hpGauge.SetRatio(ratio);
	m_hpGauge.Update(deltaTime);
}

void GameHUD::Draw()
{
	// îÌíeéûÇÃÉtÉâÉbÉVÉÖ
	if (m_hitFlash > 0.0f)
	{
		const float alpha = HIT_FLASH_ALPHA * (m_hitFlash / HIT_FLASH_TIME);
		m_panel.DrawSprite(
			m_white,
			{ 0.0f, 0.0f },
			{ static_cast<float>(SCREEN_WIDTH), static_cast<float>(SCREEN_HEIGHT) },
			DirectX::XMFLOAT4(0.9f, 0.05f, 0.05f, alpha));
	}

	m_hpGauge.Draw();
	DrawTexts();
}

void GameHUD::DrawTexts()
{
	TextRenderer& text = TextRenderer::Instance();
	const float screenWidth = static_cast<float>(SCREEN_WIDTH);

	// HUDópÇÃê›íËÇ…Ç∑ÇÈ
	// égópå„Ç…å≥Ç…ñﬂÇ∑
	const int prevSize = text.GetFontSize();
	text.SetFontSize(static_cast<int>(HUD_FONT_SIZE));
	text.SetCharacterSpacing(0.0f);
	text.SetLineSpacing(0.0f);
	text.SetMaxWidth(0.0f);

	TextStyle style;
	style.enableShadow = true;

	// âEè„Ç…äKëw
	style.align = TextAlign::Right;
	text.DrawString(
		u8"äKëw" + std::to_string(m_floor),
		screenWidth - MARGIN ,MARGIN,style);

	text.SetFontSize(prevSize);

}

void GameHUD::OnPlayerHit()
{
	m_hitFlash = HIT_FLASH_TIME;
}
