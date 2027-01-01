#pragma once
#include <DirectXMath.h>

class Camera;

class ReturnGate final
{
    friend class SuspendSystem;
public:
	void Place(int tileX, int tileY);
	void Clear();

	bool IsActive() const;
	bool IsPlayerOn(const DirectX::XMFLOAT3& playerPos) const;

	DirectX::XMFLOAT3 GetPosition() const;

	void Draw(const Camera& camera) const;

private:
	bool m_active = false;
	int m_tileX = 0;
	int m_tileY = 0;
};