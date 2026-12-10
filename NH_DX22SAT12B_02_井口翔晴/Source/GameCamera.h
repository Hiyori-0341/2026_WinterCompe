#pragma once
#include "Camera.h"

class GameCamera final :public Camera
{
public:
	GameCamera();

	void SetTargetPos(const DirectX::XMFLOAT3& pos);
	void Update() override;
	void SetOffset(const DirectX::XMFLOAT3& offset);
	const DirectX::XMFLOAT3& GetOffset() const;

private:
	DirectX::XMFLOAT3 m_targetPos;
	DirectX::XMFLOAT3 m_offset;
};
