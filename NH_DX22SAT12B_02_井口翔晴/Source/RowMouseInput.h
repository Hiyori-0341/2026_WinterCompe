#pragma once

#include <Windows.h>
#include <DirectXMath.h>


// マウス入力を行うクラス
// ゲームプレイ中のマウス入力を処理するためのクラス
class RowMouseInput
{
public:
	bool Init(HWND hwnd);
	void UnInit();
	void HandleInput(LPARAM lParam);
	DirectX::XMFLOAT2 TakeDelta();
	void SetCaptured(bool enabled);
	bool IsCaptured() const;

private:
	HWND m_window = nullptr;
	DirectX::XMFLOAT2 m_delta = { 0.0f, 0.0f };
	bool m_captured = false;

};

