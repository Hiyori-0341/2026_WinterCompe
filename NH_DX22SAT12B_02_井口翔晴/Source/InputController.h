#pragma once
#include <windows.h>
#include <Xinput.h>
#include "Defines.h"

#pragma comment(lib, "xinput.lib")

class InputController
{
public:
	InputController(int controller);
	~InputController();


	HRESULT Init();
	void UnInit();
	void Update();

	//スティック取得
	Float2 GetLeftStick();
	Float2 GetRightStick();

	//デッドゾーン設定
	static float ApplyDeadZone(float value, float deadZone = 0.15f);

	//ボタン入力
	bool IsButtonPress  (WORD button);
	bool IsButtonTrigger(WORD button);
	bool IsButtonRelease(WORD button);
	bool IsButtonRepeat (WORD button);

	//トリガー取得
	float GetLeftTrigger();
	float GetRightTrigger();


	//振動
	void SetVibration(float left,  float right,bool isLeftVib = true,bool isRightVib = true);

	//接続状態
	bool IsConnected() { return m_isConnected; }

private:
	static constexpr int BUTTON_BIT_CNT  = 16;	  //
	static constexpr int REPEAT_DELAY    = 30;	  //押しっぱなしでリピート(フレーム)
	static constexpr int REPEAT_INTERVAL =  6;	  //リピート間隔(フレーム)

	int m_controller;
	int m_holdFrames[BUTTON_BIT_CNT];
	bool m_isConnected;
	XINPUT_STATE m_state;
	XINPUT_STATE m_prevState{};

};
