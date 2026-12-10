#pragma once
#include "Texture.h"
#include "UIGauge.h"

class Health;

/// <summary>
/// ƒQ[ƒ€‰æ–Ê‚ÌHUD‚ğ‚Ü‚Æ‚ß‚é
/// ŠK‘w•\¦‚â’e”“™
/// </summary>
class GameHUD
{
public:
	GameHUD();

	void Update(float deltaTime, const Health& playerHealth);
	void Draw();

private:
	Texture m_white;
	UIGauge m_hpGauge;
};