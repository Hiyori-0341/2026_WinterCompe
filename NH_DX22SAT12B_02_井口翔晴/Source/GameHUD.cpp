#include "GameHUD.h"
#include "Health.h"
#include "Defines.h"

namespace
{
	constexpr float MARGIN = 24.0f;
	constexpr float HP_WIDTH = 320.0f;
	constexpr float HP_HEIGHT = 26.0f;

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
{
	const unsigned int white = 0xffffffff;
	m_white.Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &white);

	// 左上に配置
	m_hpGauge.SetPos({
		-SCREEN_WIDTH * 0.5f + MARGIN + HP_WIDTH * 0.5f,
		 SCREEN_HEIGHT * 0.5f + MARGIN - HP_HEIGHT * 0.5f
		});

}

void GameHUD::Update(float deltaTime, const Health& playerHealth)
{
	const float ratio = playerHealth.GetRatio();
	m_hpGauge.SetFrontColor(HPColor(ratio));
	m_hpGauge.SetRatio(ratio);
	m_hpGauge.Update(deltaTime);
}

void GameHUD::Draw()
{
	m_hpGauge.Draw();
}