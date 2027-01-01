#pragma once
#include <vector>
#include "Bullet.h"
#include "ShotRequest.h"

class Camera;

class BulletManager
{
    friend class SuspendSystem;
public:
	void Spawn(const ShotRequest& shot);

	void Update(float deltaTime);
	void Draw(const Camera& camera)const;
	void Clear();

	std::vector<Bullet>& GetBullets();

	void SetColor(const DirectX::XMFLOAT4& color);

private:
	std::vector<Bullet> m_bullets;

	DirectX::XMFLOAT4 m_color{ 1.0f, 1.0f, 1.0f, 1.0f };
	bool m_useColor = false;
};