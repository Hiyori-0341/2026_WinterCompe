#pragma once
#include "Transform.h"
#include "ModelRenderer.h"
#include  "Health.h"
#include "ShotRequest.h"
#include "WeaponInstance.h"
#include <vector>

class Camera;

class Player
{
    friend class SuspendSystem;
public:
	Player();
	~Player();

	bool Init(WeaponID initialWeapon);
	void Update(float deltaTime);
	void UpdateAim(const DirectX::XMFLOAT3& target);
	void UpdateFire(float deltaTime);

	void Draw(const Camera& camera);
#ifdef _DEBUG
	void DrawDebug(const Camera& camera);
#endif


	const Transform& GetTransform() const;
	DirectX::XMFLOAT3 GetForward() const;
	float GetRadius() const;

	void SetPosition(const DirectX::XMFLOAT3& pos);

	std::vector<ShotRequest> TakeShots();
	void ClearShotRequests();

private:
	Transform m_transform;
	ModelRenderer m_renderer;

	std::vector<ShotRequest> m_pendingShots;

	float m_moveSpeed;

	float m_aimYaw;
	float m_modelYawOffset;

public:
	const WeaponInstance& GetEquipmentWeapon() const;
	bool EquipWeapon(const WeaponInstance& weapon);
	
private:
	WeaponInstance m_weapon;

	float m_fireTimer;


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