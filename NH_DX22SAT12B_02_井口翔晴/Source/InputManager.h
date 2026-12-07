#pragma once
#include "InputAction.h"
#include "InputKeyboard.h"
#include "InputController.h"

// Owns input devices only. Sound lifetime belongs to Main.
class InputManager
{
public:
    static InputManager& Instance();
    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;
    InputManager(InputManager&&) = delete;
    InputManager& operator=(InputManager&&) = delete;

    HRESULT Init();
    void UnInit();
    void Update(); // Once per application frame, before scene updates.

    bool IsPress(InputAction action);
    bool IsTrigger(InputAction action);
    bool IsRelease(InputAction action);
    bool IsRepeat(InputAction action);
#ifdef _DEBUG
    bool IsPress(DebugKey debug);
    bool IsTrigger(DebugKey debug);
    bool IsRelease(DebugKey debug);
    bool IsRepeat(DebugKey debug);
#endif
    Float2 GetMoveAxis();
    InputController& GetController() { return m_controller; }

    // Compatibility access for the existing Input.h API.
    bool IsKeyPress(BYTE key);
    bool IsKeyTrigger(BYTE key);
    bool IsKeyRelease(BYTE key);
    bool IsKeyRepeat(BYTE key);
private:
    InputManager() = default;
    struct Binding { BYTE key; BYTE alternateKey; WORD button; };
    Binding GetBinding(InputAction action) const;
    InputKeyboard m_keyboard;
    InputController m_controller{0};
    bool m_initialized = false;
};
