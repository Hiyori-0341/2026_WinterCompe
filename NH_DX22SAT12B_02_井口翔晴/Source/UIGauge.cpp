#include "UIGauge.h"

namespace 
{
	float clamp01(float value)
	{
		if (value < 0.0f)	return 0.0f;
		if (value > 1.0f)	return 1.0f;
		return value;
	}
}

UIGauge::UIGauge(Texture& white, const UIGaugeStyle style)
	: m_white(white)
	, m_style(style)
	, m_pos(0.0f, 0.0f)
	, m_ratio(1.0f)
	, m_lagRatio(1.0f)
	, m_lagTimer(0.0f)
{

}

void UIGauge::SetPos(const DirectX::XMFLOAT2& center)
{
	m_pos = center;
}

void UIGauge::SetRatio(float ratio)
{
	ratio = clamp01(ratio);

	// 新たに減った時だけ、残像の待ち時間をやり直す
	if(ratio < m_ratio)
	{
		m_lagTimer = 0.0f;
	}

	m_ratio = ratio;
}

void UIGauge::SetFrontColor(const DirectX::XMFLOAT4& color)
{
	m_style.frontColor = color;
}

void UIGauge::SnapLag()
{
	m_lagRatio = m_ratio;
}

void UIGauge::Update(float deltaTime)
{
	// 回復したとき、追い付いているときは残像を現在地に合わせる
	if (m_lagRatio <= m_ratio)
	{
		m_lagRatio = m_ratio;
		return;
	}

	m_lagTimer += deltaTime;
	if (m_lagTimer < m_style.lagDelay) return;

	m_lagRatio -= m_style.lagSpeed * deltaTime;
	if (m_lagRatio < m_ratio)
	{
		m_lagRatio = m_ratio;
	}
}

void UIGauge::Draw()
{
	if (!IsVisible())	return;

	//奥から順に背景、残像、現在幅
	DrawSprite(m_white, m_pos, m_style.size, m_style.backColor);
	DrawBar(m_lagRatio, m_style.lagColor);
	DrawBar(m_ratio, m_style.frontColor);

}

void UIGauge::DrawBar(float ratio, const DirectX::XMFLOAT4& color)
{
	const float innerWidth  = m_style.size.x - m_style.border * 2.0f;
	const float innerHeight = m_style.size.y - m_style.border * 2.0f;
	if (innerWidth <= 0.0f || innerHeight <= 0.0f)return;

	const float width = innerWidth * ratio;
	if (width <= 0.0f) return;

	// DrawSpriteは中心の座標を取得するので、左端＋長さの半分が中心になる
	const float left = m_pos.x - innerWidth * 0.5f;
	DrawSprite(
		m_white,
		{ left + width * 0.5f, m_pos.y },
		{ width,innerHeight },
		color
	);

}
