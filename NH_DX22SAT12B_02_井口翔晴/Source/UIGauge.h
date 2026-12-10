#pragma once
#include <DirectXMath.h>
#include "UIBase.h"

struct UIGaugeStyle
{
	DirectX::XMFLOAT2 size{ 320.0f,26.0f };		// ˜g‚ğŠÜ‚ñ‚¾‘S‘Ì‚Ì‘å‚«‚³
	
	DirectX::XMFLOAT4 backColor { 0.05f,0.05f,0.05f,0.75f };	// ”wŒiF
	DirectX::XMFLOAT4 frontColor{ 0.25f,0.85f,0.35f,1.0f };	// ‘OŒiF
	DirectX::XMFLOAT4 lagColor  { 0.95f,0.95f,0.95f,0.9f };	// ’x‰„ƒo[‚ÌF

	float border   = 3.0f;	// ˜g‚Ì‘¾‚³
	float lagDelay = 0.4f;	// Œ¸‚Á‚Ä‚©‚çc‘œ‚ªk‚Ş‚Ü‚Å‚ÌŠÔ
	float lagSpeed = 0.6f;	// c‘œ‚ªk‚Ş‘¬“x
};

class UIGauge : public UIBase
{
public:
	explicit UIGauge(Texture& white, const UIGaugeStyle style = UIGaugeStyle());

	void SetPos(const DirectX::XMFLOAT2& center);

	void SetRatio(float ratio);

	void SetFrontColor(const DirectX::XMFLOAT4& color);

	void SnapLag();

	void Update(float deltaTime) override;
	void Draw() override;

private:

	void DrawBar(float ratio, const DirectX::XMFLOAT4& color);

private:
	Texture& m_white;
	UIGaugeStyle m_style;
	DirectX::XMFLOAT2 m_pos;

	float m_ratio;
	float m_lagRatio;
	float m_lagTimer;
};