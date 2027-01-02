#include "InputManager.h"
#include <cmath>

InputManager& InputManager::Instance()
{
    static InputManager instance;
    return instance;
}

HRESULT InputManager::Init()
{
    if (m_initialized)
    {
        return S_OK;
    }

    HRESULT result = m_keyboard.InitInput();
    if (FAILED(result))
    {
        return result;
    }

    result = m_controller.Init();
    if (FAILED(result))
    {
        m_keyboard.UninitInput();
        return result;
    }

    if (!m_rawMouse.Init(m_window))
    {
        m_controller.UnInit();
        m_keyboard.UninitInput();
        return E_FAIL;
    }

    m_aimSample = {};

    m_aimCursor.Reset();
    m_initialized = true;
    return S_OK;
}

void InputManager::UnInit()
{
    if (!m_initialized)
    {
        return;
    }

    m_rawMouse.UnInit();
    m_aimSample = {};

    m_controller.UnInit();
    m_keyboard.UninitInput();
    m_aimCursor.Reset();
    m_initialized = false;
}

void InputManager::Update(float deltaTime)
{
    if (!m_initialized)
    {
        return;
    }

    m_keyboard.UpdateInput();
    m_controller.Update();

	// 照準入力の更新
	UpdateAim(deltaTime);
}

bool InputManager::IsPress(InputAction action)
{
    if (!m_initialized)
    {
        return false;
    }

    const Binding binding = GetBinding(action);

    // 未割り当てのキーやボタンは問い合わせない。
    const bool primaryKey = binding.key != 0 &&
        m_keyboard.IsKeyPress(binding.key);

    const bool alternateKey = binding.alternateKey != 0 &&
        m_keyboard.IsKeyPress(binding.alternateKey);

    const bool controllerButton = binding.button != 0 &&
        m_controller.IsButtonPress(binding.button);

    return primaryKey || alternateKey || controllerButton;
}

bool InputManager::IsTrigger(InputAction action)
{
    if (!m_initialized)
    {
        return false;
    }

    const Binding binding = GetBinding(action);

    // 未割り当てのキーやボタンは問い合わせない。
    const bool primaryKey = binding.key != 0 &&
        m_keyboard.IsKeyTrigger(binding.key);

    const bool alternateKey = binding.alternateKey != 0 &&
        m_keyboard.IsKeyTrigger(binding.alternateKey);

    const bool controllerButton = binding.button != 0 &&
        m_controller.IsButtonTrigger(binding.button);

    return primaryKey || alternateKey || controllerButton;
}

bool InputManager::IsRelease(InputAction action)
{
    if (!m_initialized)
    {
        return false;
    }

    const Binding binding = GetBinding(action);

    // 未割り当てのキーやボタンは問い合わせない。
    const bool primaryKey = binding.key != 0 &&
        m_keyboard.IsKeyRelease(binding.key);

    const bool alternateKey = binding.alternateKey != 0 &&
        m_keyboard.IsKeyRelease(binding.alternateKey);

    const bool controllerButton = binding.button != 0 &&
        m_controller.IsButtonRelease(binding.button);

    return primaryKey || alternateKey || controllerButton;
}

bool InputManager::IsRepeat(InputAction action)
{
    if (!m_initialized)
    {
        return false;
    }

    const Binding binding = GetBinding(action);

    // 未割り当てのキーやボタンは問い合わせない。
    const bool primaryKey = binding.key != 0 &&
        m_keyboard.IsKeyRepeat(binding.key);

    const bool alternateKey = binding.alternateKey != 0 &&
        m_keyboard.IsKeyRepeat(binding.alternateKey);

    const bool controllerButton = binding.button != 0 &&
        m_controller.IsButtonRepeat(binding.button);

    return primaryKey || alternateKey || controllerButton;
}

Float2 InputManager::GetMoveAxis()
{
    if (!m_initialized)
    {
        return {0.0f, 0.0f};
    }

    Float2 axis = m_controller.GetLeftStick();

    axis.x += (IsPress(InputAction::Right) ? 1.0f : 0.0f)
        - (IsPress(InputAction::Left) ? 1.0f : 0.0f);

    axis.y += (IsPress(InputAction::Up) ? 1.0f : 0.0f)
        - (IsPress(InputAction::Down) ? 1.0f : 0.0f);

    // 入力を合成しても斜め方向の最大速度が上がらないようにする。
    const float length = std::sqrt(axis.x * axis.x + axis.y * axis.y);
    if (length > 1.0f)
    {
        axis.x /= length;
        axis.y /= length;
    }

    return axis;
}

InputController& InputManager::GetController()
{
    return m_controller;
}

void InputManager::SetWindow(HWND window)
{
    m_window = window;
    m_aimCursor.Reset();
}

const AimInput& InputManager::GetAimInput() const
{
    return m_aimCursor.GetInput();
}

void InputManager::SetAimCursorSpeed(float pixelsPerSecond)
{
    m_aimCursor.SetSpeed(pixelsPerSecond);
}
#ifdef _DEBUG

bool InputManager::IsPress(DebugKey debug)
{
    const int key = GetDebugBinding(debug);
    return key != 0 && IsKeyPress(static_cast<BYTE>(key));
}

bool InputManager::IsTrigger(DebugKey debug)
{
    const int key = GetDebugBinding(debug);
    return key != 0 && IsKeyTrigger(static_cast<BYTE>(key));
}

bool InputManager::IsRelease(DebugKey debug)
{
    const int key = GetDebugBinding(debug);
    return key != 0 && IsKeyRelease(static_cast<BYTE>(key));
}

bool InputManager::IsRepeat(DebugKey debug)
{
    const int key = GetDebugBinding(debug);
    return key != 0 && IsKeyRepeat(static_cast<BYTE>(key));
}
#endif

bool InputManager::IsKeyPress(BYTE key)
{
    if (!m_initialized)
    {
        return false;
    }

    return m_keyboard.IsKeyPress(key);
}

bool InputManager::IsKeyTrigger(BYTE key)
{
    if (!m_initialized)
    {
        return false;
    }

    return m_keyboard.IsKeyTrigger(key);
}

bool InputManager::IsKeyRelease(BYTE key)
{
    if (!m_initialized)
    {
        return false;
    }

    return m_keyboard.IsKeyRelease(key);
}

bool InputManager::IsKeyRepeat(BYTE key)
{
    if (!m_initialized)
    {
        return false;
    }

    return m_keyboard.IsKeyRepeat(key);
}

// 操作の割り当てはここへ集約する。
InputManager::Binding InputManager::GetBinding(InputAction action) const
{
    switch (action)
    {
	case InputAction::Fire:     return { VK_LBUTTON, 0,  XINPUT_GAMEPAD_RIGHT_SHOULDER };
	case InputAction::Dash:     return { VK_RBUTTON, 0,  XINPUT_GAMEPAD_LEFT_SHOULDER };
    case InputAction::Reload:   return { 'R',        0,  XINPUT_GAMEPAD_X };
    case InputAction::Decide:   return { VK_RETURN,  0,  XINPUT_GAMEPAD_A};
    case InputAction::Cancel:   return { VK_ESCAPE,  0,  XINPUT_GAMEPAD_B};
    case InputAction::Pause:    return { VK_ESCAPE,  0,  XINPUT_GAMEPAD_START};
    case InputAction::Up:       return { VK_UP,     'W', XINPUT_GAMEPAD_DPAD_UP};
    case InputAction::Down:     return { VK_DOWN,   'S', XINPUT_GAMEPAD_DPAD_DOWN};
    case InputAction::Left:     return { VK_LEFT,   'A', XINPUT_GAMEPAD_DPAD_LEFT};
    case InputAction::Right:    return { VK_RIGHT,  'D', XINPUT_GAMEPAD_DPAD_RIGHT};
    case InputAction::Reset:    return { 'R',        0,  XINPUT_GAMEPAD_X};
    case InputAction::Interact: return { 'F',        0,  XINPUT_GAMEPAD_Y };
    }

    return {};
}

void InputManager::UpdateAim(float deltaTime)
{
    AimSample sample{};

    // ウィンドウが操作対象になっているか確認する
    const bool windowActive = 
		m_window != nullptr&&
		GetForegroundWindow() == m_window &&
        !IsIconic(m_window);

    if (windowActive)
    {
        RECT client{};

        if(GetClientRect(m_window, &client))
        {
			const LONG width = client.right - client.left;
            const LONG height = client.bottom - client.top;

            sample.vpSize = 
            { static_cast<float>(width), 
              static_cast<float>(height) };

			sample.active = width > 0 && height > 0;

            // デスクトップ全体の座標を取得する
            POINT mouse{};

            if (GetCursorPos(&mouse) &&
                ScreenToClient(m_window, &mouse))
            {
                // 左上を原点とする座標へ変換
                sample.mousePos = 
                { static_cast<float>(mouse.x), 
				  static_cast<float>(mouse.y) };

                sample.mouseValid = 
					mouse.x >= 0 && mouse.x < width&&
					mouse.y >= 0 && mouse.y < height;
            }

			// デッドゾーン適用済みの右スティックを取得する
			const Float2 rightStick = m_controller.GetRightStick();

            sample.rightStick = 
			{ 
                rightStick.x,
                rightStick.y };
		}
    }

    // フォーカスやウィンドウ位置の変化を反映する
    m_rawMouse.SetCaptured(m_rawMouse.IsCaptured());

    const auto mouseDelta = m_rawMouse.TakeDelta();

    if (sample.active)
    {
        sample.mouseDelta = mouseDelta;
    }

    m_aimSample = sample;

    // 非アクティブ状態の時も渡して、古い標準を無効にする
	m_aimCursor.Update(sample, deltaTime);
}

#ifdef _DEBUG

int InputManager::GetDebugBinding(DebugKey debug) const
{
    switch (debug)
    {
    case DebugKey::ToggleDebugGui:  return VK_F1;
    case DebugKey::DamagePlayer:    return VK_F2;
    case DebugKey::HealPlayer:      return VK_F3;
    case DebugKey::NextFloor:       return VK_F4;
    }

    return 0;
}

#endif

const AimSample& InputManager::GetAimSample() const
{
	return m_aimSample;
}

void InputManager::HandleRawMouseInput(LPARAM lParam)
{
	m_rawMouse.HandleInput(lParam);
}

void InputManager::SetGamePlayMouseMode(bool enabled)
{
	m_rawMouse.SetCaptured(enabled);
}

bool InputManager::IsGamePlayMouseMode() const
{
	return m_rawMouse.IsCaptured();
}