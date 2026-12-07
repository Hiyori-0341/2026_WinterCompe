#include "Input.h"
#include "InputKeyboard.h"

namespace { InputKeyboard keyboard; }
HRESULT InitInput() { return keyboard.InitInput(); }
void UninitInput() { keyboard.UninitInput(); }
void UpdateInput() { keyboard.UpdateInput(); }
bool IsKeyPress(BYTE key) { return keyboard.IsKeyPress(key); }
bool IsKeyTrigger(BYTE key) { return keyboard.IsKeyTrigger(key); }
bool IsKeyRelease(BYTE key) { return keyboard.IsKeyRelease(key); }
bool IsKeyRepeat(BYTE key) { return keyboard.IsKeyRepeat(key); }