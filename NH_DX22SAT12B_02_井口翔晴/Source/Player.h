#pragma once
#include "Transform.h"
#include "ModelRenderer.h"
#include  "Health.h"

class Camera;
class BulletManager;

class Player
{
public:
	Player();
	~Player();

	bool Init();
	void Update(float deltaTime);
	void UpdateAim(const Camera& camera);
	void UpdateFire(float deltaTime, BulletManager& bullets);

	void Draw(const Camera& camera);
#ifdef _DEBUG
	void DrawDebug(const Camera& camera);
#endif


	const Transform& GetTransform() const;
	DirectX::XMFLOAT3 GetForward() const;
	float GetRadius() const;

	void SetPosition(const DirectX::XMFLOAT3& pos);

private:
	Transform m_transform;
	ModelRenderer m_renderer;

	float m_moveSpeed;

	float m_aimYaw;
	float m_modelYawOffset;
	float m_fireTimer;
	float m_fireInterval;

	float m_radius;
public:
	Health& GetHealth();
	const Health& GetHealth() const;

private:
	Health m_health;

public:
	// É_ÉÅÅ[ÉWÇéÛÇØÇÈ
	bool TakeDamage(float damage);
	bool IsInvincible() const;

private:
	float m_invincibleTimer;
	
};