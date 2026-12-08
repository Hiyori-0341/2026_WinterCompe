#pragma once
#include "Defines.h"
#include "DirectXMath.h"

//カメラの基底クラス
class Camera
{
protected:
	DirectX::XMFLOAT3 m_pos;	//カメラの座標
	DirectX::XMFLOAT3 m_look;	//カメラの注視点
	DirectX::XMFLOAT3 m_up;		//カメラの上方向ベクトル
	float m_fovy;				//カメラの視野角
	float m_aspect;				//カメラのアスペクト比
	float m_near;				//カメラの近クリップ距離
	float m_far;				//カメラの遠クリップ距離

public:
	Camera();
	virtual ~Camera();

	//更新処理
	virtual void Update() = 0;

	DirectX::XMFLOAT4X4 GetViewMatrix(bool transpose = true) const;
	virtual DirectX::XMFLOAT4X4 GetProjectionMatrix(bool transpose = true) const;

	//座標の設定
	DirectX::XMFLOAT3 GetPos() const;

	//注視点の設定
	DirectX::XMFLOAT3 GetLook() const;

	// 画面座標から、指定した高さの地面上の座標を求める
	bool ScreenToGround(
		const DirectX::XMFLOAT2& screenPos, 
		const DirectX::XMFLOAT2& viewportSize,
		float groundY,
		DirectX::XMFLOAT3& worldPos) const;
};