#pragma once
#include <DirectXMath.h>

enum class AimDevice
{
	Mouse,
	Controller
};

/// <summary>
/// ゲーム側が使用する共通の照準情報
/// </summary>
struct AimInput
{
	DirectX::XMFLOAT2 pos{ 0.0f, 0.0f };
	DirectX::XMFLOAT2 vpSize{ 0.0f, 0.0f };

	AimDevice device = AimDevice::Mouse;
	bool valid = false;
};

/// <summary>
/// InputManagerから取得したフレームでの入力情報
/// </summary>
struct AimSample
{
	DirectX::XMFLOAT2 mousePos{ 0.0f, 0.0f };
	DirectX::XMFLOAT2 rightStick{ 0.0f, 0.0f };
	DirectX::XMFLOAT2 vpSize{ 0.0f, 0.0f };
	DirectX::XMFLOAT2 mouseDelta{ 0.0f, 0.0f };

	bool active = false;
	bool mouseValid = false;
};

class AimCursor
{
public:
	AimCursor();

	void Reset();
	void Update(const AimSample& sample, float deltaTime);
	void SetSpeed(float pixelsPerSecond);

	const AimInput& GetInput()const;

private:
	AimInput m_input;

	DirectX::XMFLOAT2 m_previousMouse;

	float m_speed;
	bool m_hasPosition;
	bool m_hasMouseSample;
};