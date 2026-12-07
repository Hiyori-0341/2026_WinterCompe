#pragma once
#include "Camera.h"

class GameCamera final :public Camera
{
public:
	GameCamera();

	void SetTargetPos(const DirectX::XMFLOAT3& pos);
	void Update() override;

private:
	DirectX::XMFLOAT3 m_targetPos;
	DirectX::XMFLOAT3 m_offset;
};
