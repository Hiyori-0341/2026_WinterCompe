#ifndef __INPUTKEYBOARD_H__
#define __INPUTKEYBOARD_H__

#include <Windows.h>
#undef max
#undef min

class InputKeyboard
{
public:
	InputKeyboard();
	~InputKeyboard();

	HRESULT InitInput();
	void UninitInput();
	void UpdateInput();

	bool IsKeyPress(BYTE key);
	bool IsKeyTrigger(BYTE key);
	bool IsKeyRelease(BYTE key);
	bool IsKeyRepeat(BYTE key);

private:
	HRESULT m_hr;
};

#endif // __INPUT_H__