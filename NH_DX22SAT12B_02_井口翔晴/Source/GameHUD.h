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

	void Update(float deltaTime, const Health& playerHealth, int floor, int jellyCount);
	void Draw();

private:
	void DrawTexts();

private:
	Texture m_white;
	UIGauge m_hpGauge;

	int m_floor;
	int m_jellyCount;
};