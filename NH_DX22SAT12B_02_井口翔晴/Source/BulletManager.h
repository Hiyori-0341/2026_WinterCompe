#pragma once
#include <vector>
#include "Bullet.h"

class Camera;

class BulletManager
{
public:
	void Spawn(
		const DirectX::XMFLOAT3& pos,
		const DirectX::XMFLOAT3& dir,
		float speed = 12.0f,
		float lifeTime = 1.5f,
		float radius = 0.15f);

	void Update(float deltaTime);
	void Draw(const Camera& camera);
	void Clear();

	std::vector<Bullet>& GetBullets();

private:
	std::vector<Bullet> m_bullets;
};