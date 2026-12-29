#pragma once
#include "InputAction.h"
#include "AimInput.h"
#include "InputKeyboard.h"
#include "InputController.h"
#include "RowMouseInput.h"

// 入力デバイスの更新と操作の割り当てをまとめる。音声は管理しない。
class InputManager
{
public:
    static InputManager& Instance();

    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;
    InputManager(InputManager&&) = delete;
    InputManager& operator=(InputManager&&) = delete;

    // 初期化・終了・フレーム更新
    HRESULT Init();
    void UnInit();
    void Update(float deltaTime = 1.0f / fFPS);

    // 操作名による入力取得
    bool IsPress(InputAction action);
    bool IsTrigger(InputAction action);
    bool IsRelease(InputAction action);
    bool IsRepeat(InputAction action);

    // 移動入力とコントローラーの取得
    Float2 GetMoveAxis();
    InputController& GetController();

    // 照準入力の設定・取得
    void SetWindow(HWND window);
    const AimInput& GetAimInput() const;
    void SetAimCursorSpeed(float pixelsPerSecond);

#ifdef _DEBUG
    // 開発中の確認に使う入力
    bool IsPress(DebugKey debug);
    bool IsTrigger(DebugKey debug);
    bool IsRelease(DebugKey debug);
    bool IsRepeat(DebugKey debug);
#endif

    // 既存のInput.hから呼び出す互換用のキー入力
    bool IsKeyPress(BYTE key);
    bool IsKeyTrigger(BYTE key);
    bool IsKeyRelease(BYTE key);
    bool IsKeyRepeat(BYTE key);

private:
    InputManager() = default;

    // 一つの操作に割り当てるキーとボタン
    struct Binding
    {
        BYTE key = 0;
        BYTE alternateKey = 0;
        WORD button = 0;
    };

    // 内部処理
    Binding GetBinding(InputAction action) const;
    void UpdateAim(float deltaTime);

#ifdef _DEBUG
    int GetDebugBinding(DebugKey debug) const;
#endif

    // 入力デバイス。番号0は最初のコントローラーを表す。
    InputKeyboard m_keyboard;
    InputController m_controller{0};

    // 共通の照準座標
    AimCursor m_aimCursor;

    // 動作状態
    HWND m_window = nullptr;
    bool m_initialized = false;

private:
    RowMouseInput m_rawMouse;
	AimSample m_aimSample;

public:
    const AimSample& GetAimSample() const;
	void HandleRawMouseInput(LPARAM lParam);
	void SetGamePlayMouseMode(bool enabled);
	bool IsGamePlayMouseMode() const;

};