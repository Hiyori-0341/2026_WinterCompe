#include "InputController.h"
#include <cmath>

InputController::InputController(int controller)
	: m_controller(controller)
	, m_state()
	, m_holdFrames{}
	, m_isConnected(false)
{
	ZeroMemory(&m_state, sizeof(XINPUT_STATE));
}

InputController::~InputController()
{
}

HRESULT InputController::Init()
{
    for (int& frames : m_holdFrames) frames = 0;
	ZeroMemory(&m_state, sizeof(XINPUT_STATE));
	ZeroMemory(&m_prevState, sizeof(XINPUT_STATE));

	// ”ÍˆÍŠO‚Ì”Ô†‚¾‚¯‚Í–¾Šm‚È¸”s‚Æ‚µ‚Ä•Ô‚·
	if (m_controller < 0 || m_controller >= XUSER_MAX_COUNT)
	{
		return E_INVALIDARG;
	}

	m_isConnected = (XInputGetState(m_controller, &m_state) == ERROR_SUCCESS);
	return S_OK;
}

void InputController::UnInit()
{
    SetVibration(0.0f, 0.0f);
}

void InputController::Update()
{
	m_prevState = m_state;

	XINPUT_STATE state;
	ZeroMemory(&state, sizeof(XINPUT_STATE));

	if(XInputGetState(m_controller, &state) == ERROR_SUCCESS)
	{
		m_state = state;
		m_isConnected = true;
	}
	else
	{
		// ƒRƒ“ƒgƒ[ƒ‰[‚ªÚ‘±‚³‚ê‚Ä‚¢‚È‚¢ê‡Aó‘Ô‚ğƒŠƒZƒbƒg
		ZeroMemory(&m_state, sizeof(XINPUT_STATE));
		m_isConnected = false;
	}

	for(int i = 0; i < BUTTON_BIT_CNT; ++i)
	{
		WORD buttonMask = static_cast<DWORD>(1 << i);
		if(m_state.Gamepad.wButtons & buttonMask)
		{
			if (m_holdFrames[i] < REPEAT_DELAY + REPEAT_INTERVAL) ++m_holdFrames[i]; else m_holdFrames[i] = REPEAT_DELAY + 1;
		}
		else
		{
			m_holdFrames[i] = 0;
		}
	}
}

Float2 InputController::GetLeftStick()
{
	Float2 stick;
	stick.x = m_state.Gamepad.sThumbLX / (m_state.Gamepad.sThumbLX < 0 ? 32768.0f : 32767.0f); // -1.0f`1.0f‚É³‹K‰»
	stick.y = m_state.Gamepad.sThumbLY / (m_state.Gamepad.sThumbLY < 0 ? 32768.0f : 32767.0f); // -1.0f`1.0f‚É³‹K‰»
	stick.x = ApplyDeadZone(stick.x);
    stick.y = ApplyDeadZone(stick.y);
    return stick;
}

Float2 InputController::GetRightStick()
{
	Float2 stick;
	stick.x = m_state.Gamepad.sThumbRX / (m_state.Gamepad.sThumbRX < 0 ? 32768.0f : 32767.0f); // -1.0f`1.0f‚É³‹K‰»
	stick.y = m_state.Gamepad.sThumbRY / (m_state.Gamepad.sThumbRY < 0 ? 32768.0f : 32767.0f); // -1.0f`1.0f‚É³‹K‰»
	stick.x = ApplyDeadZone(stick.x);
    stick.y = ApplyDeadZone(stick.y);
    return stick;
}

float InputController::ApplyDeadZone(float value, float deadZone)
{
	if (!std::isfinite(value) || !std::isfinite(deadZone)) return 0.0f;
    deadZone = deadZone < 0.0f ? 0.0f : deadZone;
    if (deadZone >= 1.0f || std::fabs(value) <= deadZone) return 0.0f;
    value = value < -1.0f ? -1.0f : (value > 1.0f ? 1.0f : value);
    return std::copysign((std::fabs(value) - deadZone) / (1.0f - deadZone), value);
}

bool InputController::IsButtonPress(WORD button)
{
	return (m_state.Gamepad.wButtons & button) != 0;
}

bool InputController::IsButtonTrigger(WORD button)
{
	return ((m_state.Gamepad.wButtons & button) != 0)
		&& ((m_prevState.Gamepad.wButtons & button) == 0);
}

bool InputController::IsButtonRelease(WORD button)
{
	return ((m_state.Gamepad.wButtons & button) == 0)
		&& ((m_prevState.Gamepad.wButtons & button) != 0);
}

bool InputController::IsButtonRepeat(WORD button)
{
	for(int i = 0;i < BUTTON_BIT_CNT; ++i)
	{
		if (button != (1 << i)) continue;

		int frames = m_holdFrames[i];
		if (frames == 1) return true;
		if (frames > REPEAT_DELAY)
		{
			return (frames - REPEAT_DELAY) % REPEAT_INTERVAL == 0;
		}

		return false;
	}
	return false;
}

float InputController::GetLeftTrigger()
{
	return static_cast<float>(m_state.Gamepad.bLeftTrigger) / 255.0f;	// 0.0f`1.0f‚É³‹K‰»
}

float InputController::GetRightTrigger()
{
	return static_cast<float>(m_state.Gamepad.bRightTrigger) / 255.0f;	// 0.0f`1.0f‚É³‹K‰»
}

void InputController::SetVibration(float left, float right, bool leftVib, bool rightVib)
{
    auto motor = [](float value, bool enabled) -> WORD {
        if (!enabled || !std::isfinite(value)) return 0;
        value = value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
        return static_cast<WORD>(value * 65535.0f);
    };
    XINPUT_VIBRATION vibration{};
    vibration.wLeftMotorSpeed = motor(left, leftVib);
    vibration.wRightMotorSpeed = motor(right, rightVib);
    if (m_controller >= 0 && m_controller < XUSER_MAX_COUNT)
        XInputSetState(m_controller, &vibration);
}