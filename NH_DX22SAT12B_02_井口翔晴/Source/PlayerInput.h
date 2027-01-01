#pragma once
#include <DirectXMath.h>
#include "AimInput.h"

class Camera;

class PlayerInput
{
    friend class SuspendSystem;

public:
	void Reset();
	void Update(
		const AimSample& input,
		const Camera& camera,
		const DirectX::XMFLOAT3& playerPos, 
		float deltaTime);
	void Draw(
		const Camera& camera,
		const DirectX::XMFLOAT3& playerPos)const;

	const DirectX::XMFLOAT3& GetTarget() const;
	bool IsValid() const;
	float GetRadius() const;

private:
	static constexpr float RADIUS = 2.0f;
	static constexpr float MOUSE_SENSITIVITY = 0.015f;


	DirectX::XMFLOAT2 m_offset{};
	DirectX::XMFLOAT3 m_target{};
	AimDevice m_device = AimDevice::Controller;

	bool m_valid = false;

};

