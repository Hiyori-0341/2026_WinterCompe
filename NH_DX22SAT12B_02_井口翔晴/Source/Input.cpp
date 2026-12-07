#include "Input.h"
#include "InputManager.h"

// Legacy entry points delegate to the same devices as the action-based API.
HRESULT InitInput() { return InputManager::Instance().Init(); }
void UninitInput() { InputManager::Instance().UnInit(); }
void UpdateInput() { InputManager::Instance().Update(); }
bool IsKeyPress(BYTE key) { return InputManager::Instance().IsKeyPress(key); }
bool IsKeyTrigger(BYTE key) { return InputManager::Instance().IsKeyTrigger(key); }
bool IsKeyRelease(BYTE key) { return InputManager::Instance().IsKeyRelease(key); }
bool IsKeyRepeat(BYTE key) { return InputManager::Instance().IsKeyRepeat(key); }
