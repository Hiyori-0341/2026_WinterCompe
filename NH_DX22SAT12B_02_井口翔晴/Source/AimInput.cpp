#include "AimInput.h"
#include <algorithm>
#include <cmath>

AimCursor::AimCursor()
	: m_input()
	, m_previousMouse(0.0f, 0.0f)
	, m_speed(800.0f)
	, m_hasPosition(false)
	, m_hasMouseSample(false)
{
}

void AimCursor::Reset()
{
	m_input = {};
	m_previousMouse = {};
	m_hasPosition = false;
	m_hasMouseSample = false;
}

void AimCursor::SetSpeed(float pixelsPerSecond)
{
	if (std::isfinite(pixelsPerSecond) &&
		pixelsPerSecond >= 0.0f)
	{
		m_speed = pixelsPerSecond;
	}
}

void AimCursor::Update(const AimSample& sample, float deltaTime)
{
	m_input.valid = false;

	if (!sample.active ||
		sample.vpSize.x <= 0.0f ||
		sample.vpSize.y <= 0.0f)
	{
		m_hasMouseSample = false;
		return;
	}

	// ウィンドウサイズが変わった場合も画面内の相対位置を維持する
	if (m_hasPosition &&
		m_input.vpSize.x > 0.0f &&
		m_input.vpSize.y > 0.0f)
	{
		m_input.pos.x *= 
			sample.vpSize.x / m_input.vpSize.x;

		m_input.pos.y *=
			sample.vpSize.y / m_input.vpSize.y;
	}

	m_input.vpSize = sample.vpSize;

	// 初期位置の設定
	if (!m_hasPosition)
	{
		m_input.pos = sample.mouseValid
			? sample.mousePos
			: DirectX::XMFLOAT2{
				sample.vpSize.x * 0.5f,
				sample.vpSize.y * 0.5f
		};

		m_hasPosition = true;
	}

	bool mouseMoved = false;

	if (sample.mouseValid)
	{
		if (m_hasMouseSample)
		{
			const float dx = 
				sample.mousePos.x - m_previousMouse.x;

			const float dy =
				sample.mousePos.y - m_previousMouse.y;

			mouseMoved = dx * dx + dy * dy >= 1.0f;
		}

		m_previousMouse = sample.mousePos;
		m_hasMouseSample = true;
	}
	else
	{
		m_hasMouseSample = false;
	}

	if (mouseMoved)
	{
		m_input.pos = sample.mousePos;
		m_input.device = AimDevice::Mouse;
	}
	else
	{
		auto stick = sample.rightStick;

		// 斜め入力でも最大移動速度を同じにする
		const float length = 
			std::sqrt(stick.x * stick.x + stick.y * stick.y);

		if (length > 1.0f)
		{
			stick.x /= length;
			stick.y /= length;
		}

		if (length > 0.0f &&
			std::isfinite(deltaTime) &&
			deltaTime > 0.0f)
		{
			m_input.pos.x += 
				stick.x * m_speed * deltaTime;

			m_input.pos.y -= 
				stick.y * m_speed * deltaTime;

			m_input.device = AimDevice::Controller;
		}
	}

	// 照準を画面内へ制限する
	m_input.pos.x = 
		std::clamp(
			m_input.pos.x,
			0.0f,
			sample.vpSize.x - 1.0f);

	m_input.pos.y =
		std::clamp(
			m_input.pos.y,
			0.0f,
			sample.vpSize.y - 1.0f);

	m_input.valid = true;
}


const AimInput& AimCursor::GetInput() const
{
	return m_input;
}
