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
	void Draw(const Camera& camera)const;
	void Clear();

	std::vector<Bullet>& GetBullets();

	void SetColor(const DirectX::XMFLOAT4& color);

private:
	std::vector<Bullet> m_bullets;

	DirectX::XMFLOAT4 m_color{ 1.0f, 1.0f, 1.0f, 1.0f };
	bool m_useColor = false;
};