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

	// 残り割合に応じてゲージの色を変える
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
	, m_jellyCount(0)
{
	const unsigned int white = 0xffffffff;
	m_white.Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &white);

	// 左上に配置
	m_hpGauge.SetPos({
		-SCREEN_WIDTH * 0.5f + MARGIN + HP_WIDTH * 0.5f,
		 SCREEN_HEIGHT * 0.5f - MARGIN - HP_HEIGHT * 0.5f
		});

}

void GameHUD::Update(float deltaTime, const Health& playerHealth, int floor,int jellyCount)
{
	m_hitFlash -= deltaTime;
	if (m_hitFlash < 0.0f) m_hitFlash = 0.0f;

	m_floor = floor;
	m_jellyCount = jellyCount;

	const float ratio = playerHealth.GetRatio();
	m_hpGauge.SetFrontColor(HPColor(ratio));
	m_hpGauge.SetRatio(ratio);
	m_hpGauge.Update(deltaTime);
}

void GameHUD::Draw()
{
	// 被弾時のフラッシュ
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
	const float screenHeight = static_cast<float>(SCREEN_HEIGHT);

	// HUD用の設定にする
	// 使用後に元に戻す
	const int prevSize = text.GetFontSize();
	text.SetFontSize(static_cast<int>(HUD_FONT_SIZE));
	text.SetCharacterSpacing(0.0f);
	text.SetLineSpacing(0.0f);
	text.SetMaxWidth(0.0f);

	TextStyle style;
	style.enableShadow = true;

	// 右上に階層
	style.align = TextAlign::Right;
	text.DrawString(
		u8"階層" + std::to_string(m_floor),
		screenWidth - MARGIN ,MARGIN,style);

	// 左下
	style.align = TextAlign::Left;
	const std::string material = 
		u8"ゼリー " + std::to_string(m_jellyCount);

	const float height = text.Measure(material).y;
	text.DrawString(
		material,
		MARGIN, screenHeight - MARGIN - height, style);

	text.SetFontSize(prevSize);

}

void GameHUD::OnPlayerHit()
{
	m_hitFlash = HIT_FLASH_TIME;
}
