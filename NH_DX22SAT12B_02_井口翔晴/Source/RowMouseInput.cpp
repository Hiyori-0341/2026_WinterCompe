#include "PCH.h"
#include "RowMouseInput.h"

bool RowMouseInput::Init(HWND hwnd)
{
	if (!hwnd) return false;

	RAWINPUTDEVICE device{};
	device.usUsagePage = 0x01;	// デスクトップ上のマウス
	device.usUsage = 0x02;		// マウス
	device.dwFlags = 0;         // デフォルトの動作
	device.hwndTarget = hwnd;	// 入力を受け取るウィンドウ

	// マウス入力の登録
	if (!RegisterRawInputDevices(&device, 1, sizeof(device)))
	{
		MessageBoxA(
			hwnd,
			"マウス入力の初期化に失敗",
			"Error",
			MB_OK
		);
		return false;
	}

	m_window = hwnd;
	m_delta = { 0.0f, 0.0f };
	return true;
}

void RowMouseInput::UnInit()
{
	SetCaptured(false);

	if (m_window)
	{
		RAWINPUTDEVICE device{};
		device.usUsagePage = 0x01;		// デスクトップ上のマウス
		device.usUsage = 0x02;			// マウス
		device.dwFlags = RIDEV_REMOVE;  // 登録解除
		device.hwndTarget = nullptr;
		RegisterRawInputDevices(
			&device,
			1,
			sizeof(device));

		m_window = nullptr;
	}

	m_window = nullptr;
	m_delta = { 0.0f, 0.0f };
}

void RowMouseInput::HandleInput(LPARAM lParam)
{
	if (!m_captured ||
		!m_window ||
		GetForegroundWindow() != m_window)
		return;

	RAWINPUT input{};
	UINT size = sizeof(input);

	const UINT read = GetRawInputData(
		reinterpret_cast<HRAWINPUT>(lParam),
		RID_INPUT,
		&input,
		&size,
		sizeof(RAWINPUTHEADER));

	if (read == static_cast<UINT>(-1) ||
		input.header.dwType != RIM_TYPEMOUSE)
		return;
	if (input.data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE)
		return;

	m_delta.x += static_cast<float>(input.data.mouse.lLastX);
	m_delta.y += static_cast<float>(input.data.mouse.lLastY);

}

DirectX::XMFLOAT2 RowMouseInput::TakeDelta()
{
	const auto delta = m_delta;
	m_delta = {};

	return delta;
}

void RowMouseInput::SetCaptured(bool enabled)
{
	const bool canCapture = enabled && m_window
		&& GetForegroundWindow() == m_window && !IsIconic(m_window);
	if (!canCapture)
	{
		if (m_captured)
		{
			ClipCursor(nullptr);
			SetCursor(LoadCursor(nullptr, IDC_ARROW));
		}
		m_captured = false;
		m_delta = {};
		return;
	}
	RECT client{};
	POINT topLeft{}, bottomRight{};
	if (!GetClientRect(m_window, &client))
	{
		SetCaptured(false);
		return;
	}
	bottomRight = { client.right, client.bottom };
	if (!ClientToScreen(m_window, &topLeft) || !ClientToScreen(m_window, &bottomRight))
	{
		SetCaptured(false);
		return;
	}
	const RECT bounds{ topLeft.x, topLeft.y, bottomRight.x, bottomRight.y };
	if (!ClipCursor(&bounds))
	{
		SetCaptured(false);
		return;
	}
	if (!m_captured) m_delta = {};
	m_captured = true;
	SetCursor(nullptr);
}

bool RowMouseInput::IsCaptured() const
{
	return m_captured;
}
