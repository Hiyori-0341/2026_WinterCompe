#include "InputKeyboard.h"

//--- グローバル変数
BYTE g_keyTable[256];
BYTE g_oldTable[256];
namespace { unsigned int holdFrames[256]{}; }

InputKeyboard::InputKeyboard()
	:m_hr(S_OK)
{
}

InputKeyboard::~InputKeyboard()
{
}

HRESULT InputKeyboard::InitInput()
{
    if (!GetKeyboardState(g_keyTable)) return E_FAIL;
    for (auto& frames : holdFrames) frames = 0;
    // 初回更新で押しっぱなしのキーを新規入力と誤認しないように揃える。
    memcpy_s(g_oldTable, sizeof(g_oldTable), g_keyTable, sizeof(g_keyTable));
    return S_OK;
}

void InputKeyboard::UninitInput()
{
}

void InputKeyboard::UpdateInput()
{
	// 古い入力を更新
	memcpy_s(g_oldTable, sizeof(g_oldTable), g_keyTable, sizeof(g_keyTable));
	// 現在の入力を取得
	if (!GetKeyboardState(g_keyTable)) ZeroMemory(g_keyTable, sizeof(g_keyTable));
    for (int key = 0; key < 256; ++key) {
        auto& frames = holdFrames[key];
        if (!(g_keyTable[key] & 0x80)) frames = 0;
        else if (frames < 36) ++frames;
        else frames = 31;
    }
}

bool InputKeyboard::IsKeyPress(BYTE key)
{
	return g_keyTable[key] & 0x80;
}

bool InputKeyboard::IsKeyTrigger(BYTE key)
{
	return (g_keyTable[key] ^ g_oldTable[key]) & g_keyTable[key] & 0x80;
}

bool InputKeyboard::IsKeyRelease(BYTE key)
{
	return (g_keyTable[key] ^ g_oldTable[key]) & g_oldTable[key] & 0x80;
}

bool InputKeyboard::IsKeyRepeat(BYTE key)
{

	const auto frames = holdFrames[key]; return frames == 1 || (frames > 30 && (frames - 30) % 6 == 0);
}



