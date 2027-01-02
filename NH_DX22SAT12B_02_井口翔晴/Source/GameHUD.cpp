#include "GameHUD.h"
#include "Health.h"
#include "Defines.h"
#include "TextRenderer.h"
#include "TextStyle.h"
#include "WeaponInstance.h"
#include <string>

namespace
{
	// HUDのマージンやゲージの大きさ
	constexpr float MARGIN = 24.0f;
	constexpr float HUD_FONT_SIZE = 24.0f;
	constexpr float HP_WIDTH = 320.0f;
	constexpr float HP_HEIGHT = 26.0f;

	constexpr float BOSS_HP_WIDTH = 560.0f;
	constexpr float BOSS_HP_HEIGHT = 32.0f;

	constexpr float BOSS_HP_TOP = 72.0f;

	// 被弾時のフラッシュの時間と透明度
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

	UIGaugeStyle MakeBossHPStyle()
	{
		UIGaugeStyle style;

		style.size = {
			BOSS_HP_WIDTH,
			BOSS_HP_HEIGHT
		};

		style.frontColor = {
			0.85f, 0.15f, 0.20f, 1.0f
		};

		style.lagColor = {
			1.0f, 0.70f, 0.20f, 0.9f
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
	, m_bossHPGauge(m_white, MakeBossHPStyle())
	, m_showBossHP(false)
{
	const unsigned int white = 0xffffffff;
	m_white.Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &white);

	// 左下に配置
	m_hpGauge.SetPos({
		-SCREEN_WIDTH * 0.5f + MARGIN + HP_WIDTH * 0.5f,
		-SCREEN_HEIGHT * 0.5f + MARGIN + HP_HEIGHT * 0.5f
		});

	// ボスHPゲージは上部中央に配置
	m_bossHPGauge.SetPos({
		0.0f,
		SCREEN_HEIGHT * 0.5f 
			- BOSS_HP_TOP 
			- BOSS_HP_HEIGHT * 0.5f
		});

}

void GameHUD::Update(
	float deltaTime,
	const Health& playerHealth,
	int floor,
	const WeaponInstance& weapon)
{
	m_hitFlash -= deltaTime;
	if (m_hitFlash < 0.0f) m_hitFlash = 0.0f;

	m_floor = floor;

	const float ratio = playerHealth.GetRatio();
	m_hpGauge.SetFrontColor(HPColor(ratio));
	m_hpGauge.SetRatio(ratio);
	m_hpGauge.Update(deltaTime);

	m_loadedAmmo = weapon.GetLoadedAmmo();
	m_reserveAmmo = weapon.GetReserveAmmo();
	m_infiniteReserveAmmo = weapon.HasInfiniteReserve();
	m_reloading = weapon.IsReloading();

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

	// ボスHPゲージの描画
	if (m_showBossHP)
	{
		m_bossHPGauge.Draw();
	}

	DrawTexts();
}

void GameHUD::DrawTexts()
{
	TextRenderer& text = TextRenderer::Instance();
	const float screenWidth = static_cast<float>(SCREEN_WIDTH);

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

	// 武器関連のテキスト
	std::string ammo = std::to_string(m_loadedAmmo) + u8" / ";

	// 予備弾数が無限なら∞を表示する
	if (m_infiniteReserveAmmo)
	{
		ammo += u8"∞";
	}
	else
	{
		ammo += std::to_string(m_reserveAmmo);
	}

	// リロード中ならリロード中と表示する
	if (m_reloading)
	{
		ammo = u8"リロード中";
	}

	// 右下に弾数
	text.DrawString(
		ammo,
		screenWidth - MARGIN,
		static_cast<float>(SCREEN_HEIGHT) - MARGIN - HUD_FONT_SIZE,
		style);

	text.SetFontSize(prevSize);

}

void GameHUD::OnPlayerHit()
{
	m_hitFlash = HIT_FLASH_TIME;
}

void GameHUD::UpdateBossHealth(float deltaTime, const BossHealthInfo& info)
{
	const bool wasVisible = m_showBossHP;

	m_showBossHP = 
		info.visible && info.maximum > 0.0f;

	if (!m_showBossHP)	return;

	const float ratio = info.current / info.maximum;

	m_bossHPGauge.SetRatio(ratio);

	if (!wasVisible)
	{
		m_bossHPGauge.SnapLag();
	}

	m_bossHPGauge.Update(deltaTime);
}

void GameHUD::ResetBossHealth()
{
	m_showBossHP = false;
	m_bossHPGauge.SetRatio(0.0f);
	m_bossHPGauge.SnapLag();
}
