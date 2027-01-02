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
	void UpdateDash(float deltaTime);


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

// 武器関連
public:
	const WeaponInstance& GetEquipmentWeapon() const;
	bool EquipWeapon(const WeaponInstance& weapon);
	
private:
	WeaponInstance m_weapon;
	WeaponInstance m_baseWeapon;

	float m_fireTimer;
	float m_radius;

// 体力関連
public:
	Health& GetHealth();
	const Health& GetHealth() const;

private:
	Health m_health;

//ダメージ.無敵時間関連
public:
	bool TakeDamage(float damage);
	bool IsInvincible() const;

private:
	float m_invincibleTimer;

// ダッシュ関連
public:
	bool IsDashing() const;

private:

	bool m_isDashing;				  // ダッシュ中かどうか

	DirectX::XMFLOAT2 m_dashDirection;			  // ダッシュ方向

	float m_dashTimer;				  // ダッシュ時間
	float m_dashCooldownTimer;		  // ダッシュCT
	float m_dashSpeed;				  // ダッシュ速度

};