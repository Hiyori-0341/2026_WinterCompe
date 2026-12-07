#include "InputManager.h"
#include <cmath>

InputManager& InputManager::Instance()
{
    static InputManager instance;
    return instance;
}
HRESULT InputManager::Init()
{
    if (m_initialized) return S_OK;
    HRESULT result = m_keyboard.InitInput();
    if (FAILED(result)) return result;
    result = m_controller.Init();
    if (FAILED(result)) {
        m_keyboard.UninitInput();
        return result;
    }
    m_initialized = true;
    return S_OK;
}
void InputManager::UnInit()
{
    if (!m_initialized) return;
    m_controller.UnInit();
    m_keyboard.UninitInput();
    m_initialized = false;
}
void InputManager::Update()
{
    if (!m_initialized) return;
    m_keyboard.UpdateInput();
    m_controller.Update();
}
InputManager::Binding InputManager::GetBinding(InputAction action) const
{
    switch (action) {
    case InputAction::Decide: return {VK_RETURN, 0, XINPUT_GAMEPAD_A};
    case InputAction::Cancel: return {VK_ESCAPE, 0, XINPUT_GAMEPAD_B};
    case InputAction::Pause: return {'P', 0, XINPUT_GAMEPAD_START};
    case InputAction::Up: return {VK_UP, 'W', XINPUT_GAMEPAD_DPAD_UP};
    case InputAction::Down: return {VK_DOWN, 'S', XINPUT_GAMEPAD_DPAD_DOWN};
    case InputAction::Left: return {VK_LEFT, 'A', XINPUT_GAMEPAD_DPAD_LEFT};
    case InputAction::Right: return {VK_RIGHT, 'D', XINPUT_GAMEPAD_DPAD_RIGHT};
    case InputAction::Reset: return {'R', 0, XINPUT_GAMEPAD_X};
    }
    return {0, 0, 0};
}
#define INPUT_ACTION_QUERY(Name, KeyMethod, ButtonMethod) \
bool InputManager::Name(InputAction action) { \
    if (!m_initialized) return false; \
    const Binding binding = GetBinding(action); \
    return (binding.key && m_keyboard.KeyMethod(binding.key)) \
        || (binding.alternateKey && m_keyboard.KeyMethod(binding.alternateKey)) \
        || (binding.button && m_controller.ButtonMethod(binding.button)); \
}
INPUT_ACTION_QUERY(IsPress, IsKeyPress, IsButtonPress)
INPUT_ACTION_QUERY(IsTrigger, IsKeyTrigger, IsButtonTrigger)
INPUT_ACTION_QUERY(IsRelease, IsKeyRelease, IsButtonRelease)
INPUT_ACTION_QUERY(IsRepeat, IsKeyRepeat, IsButtonRepeat)
#undef INPUT_ACTION_QUERY

#ifdef _DEBUG
bool InputManager::IsPress(DebugKey debug)
{ return debug == DebugKey::ToggleDebugGui && IsKeyPress(VK_F1); }
bool InputManager::IsTrigger(DebugKey debug)
{ return debug == DebugKey::ToggleDebugGui && IsKeyTrigger(VK_F1); }
bool InputManager::IsRelease(DebugKey debug)
{ return debug == DebugKey::ToggleDebugGui && IsKeyRelease(VK_F1); }
bool InputManager::IsRepeat(DebugKey debug)
{ return debug == DebugKey::ToggleDebugGui && IsKeyRepeat(VK_F1); }
#endif

Float2 InputManager::GetMoveAxis()
{
    if (!m_initialized) return {0.0f, 0.0f};
    Float2 axis = m_controller.GetLeftStick();
    axis.x += (IsPress(InputAction::Right) ? 1.0f : 0.0f)
        - (IsPress(InputAction::Left) ? 1.0f : 0.0f);
    axis.y += (IsPress(InputAction::Up) ? 1.0f : 0.0f)
        - (IsPress(InputAction::Down) ? 1.0f : 0.0f);
    const float length = std::sqrt(axis.x * axis.x + axis.y * axis.y);
    if (length > 1.0f) { axis.x /= length; axis.y /= length; }
    return axis;
}
bool InputManager::IsKeyPress(BYTE key)
{ return m_initialized && m_keyboard.IsKeyPress(key); }
bool InputManager::IsKeyTrigger(BYTE key)
{ return m_initialized && m_keyboard.IsKeyTrigger(key); }
bool InputManager::IsKeyRelease(BYTE key)
{ return m_initialized && m_keyboard.IsKeyRelease(key); }
bool InputManager::IsKeyRepeat(BYTE key)
{ return m_initialized && m_keyboard.IsKeyRepeat(key); }
