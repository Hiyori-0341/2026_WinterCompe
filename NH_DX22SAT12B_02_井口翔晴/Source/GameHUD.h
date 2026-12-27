#pragma once
#include "Texture.h"
#include "UIGauge.h"
#include "BossHealthInfo.h"

class Health;

/// <summary>
/// ƒQ[ƒ€‰æ–Ê‚ÌHUD‚ğ‚Ü‚Æ‚ß‚é
/// ŠK‘w•\¦‚â’e”“™
/// </summary>
class GameHUD
{
public:
	GameHUD();

	void Update(float deltaTime, const Health& playerHealth, int floor);
	void Draw();

private:
	void DrawTexts();

private:
	Texture m_white;
	UIGauge m_hpGauge;
	int m_floor;

public:
	void OnPlayerHit();	// ”í’e‚µ‚½‚Æ‚«‚ÉŒÄ‚Ô

public:
	void UpdateBossHealth(float deltaTime,const BossHealthInfo& info);
	void ResetBossHealth();

private:
	UIGauge m_bossHPGauge;
	bool m_showBossHP;

private:
	class Panel final : public UIBase
	{
	public:
		void Update(float deltaTime) override {}
		void Draw() override {}
	} m_panel;

	float m_hitFlash = 0.0f;
};