#include "Player.h"
#include "InputManager.h"
#include "Camera.h"
#include "Defines.h"
#include <cmath>

#ifdef _DEBUG
#include "Geometory.h"
#endif

constexpr float PLAYER_MOVE_SPEED = 3.0f;
constexpr float PLAYER_DASH_SPEED = 10.0f;
constexpr float PLAYER_DASH_COOLDOWN = 1.0f;
constexpr float PLAYER_DASH_DURATION = 0.25f;
constexpr float PLAYER_INVINCIBLE_TIME = 0.5f;	// 被弾後の無敵時間

Player::Player()
	: m_transform()
	, m_renderer()
	, m_aimYaw(0.0f)
	, m_modelYawOffset(0.0f)
	, m_fireTimer(0.0f)
	, m_moveSpeed(PLAYER_MOVE_SPEED)
	, m_health(100.0f)
	, m_radius(0.4f)
	, m_invincibleTimer(0.0f)
	, m_dashTimer(PLAYER_DASH_DURATION)
	, m_dashCooldownTimer(PLAYER_DASH_COOLDOWN)
	, m_dashSpeed(PLAYER_DASH_SPEED)
	, m_isDashing(false)
	, m_dashDirection({ 0.0f, 0.0f })
{}

Player::~Player()
{}

bool Player::Init(WeaponID initialWeapon)
{
	m_transform.Reset();

	m_fireTimer = 0.0f;
	m_pendingShots.clear();

	m_isDashing = false;
	m_dashTimer			= 0.0f;
	m_dashCooldownTimer = 0.0f;
	m_invincibleTimer   = 0.0f;

	if (!m_weapon.Init(initialWeapon))
	{
		return false;
	}

	// 初期武器は予備弾倉を無限にする
	m_weapon.SetInfiniteReserve();

	// 初期武器を別で保存しておく
	m_baseWeapon = m_weapon;

	return m_renderer.Load(
		ASSET("Model/Player.fbx"));
}

void Player::Update(float deltaTime)
{
	// 所持している武器が弾切れになったら、初期武器に武器を戻す
	if (m_weapon.IsOutofAmmo())
	{
		m_weapon = m_baseWeapon;
	}

	if (m_invincibleTimer > 0.0f)
	{
		m_invincibleTimer -= deltaTime;
		if (m_invincibleTimer < 0.0f) m_invincibleTimer = 0.0f;
	}

	if (m_dashCooldownTimer > 0.0f)
	{
		m_dashCooldownTimer -= deltaTime;

		// 0以下になったらダッシュ状態を解除する
		if (m_dashCooldownTimer < 0.0f)
		{
			m_dashCooldownTimer = 0.0f;
		}
	}

	InputManager &input = InputManager::Instance();

	// リロード時間を更新
	m_weapon.UpdateReload(deltaTime);

	const bool reloadPressed = input.IsTrigger(InputAction::Reload);
	const bool emptyFirePressed = 
		input.IsTrigger(InputAction::Fire) && m_weapon.IsMagazineEmpty();

	// リロード入力
	if (reloadPressed || emptyFirePressed)
	{
		m_weapon.StartReload();
	}

	// 移動入力の取得
	const Float2 axis = input.GetMoveAxis();



	// ダッシュ関連の更新
	if (input.IsTrigger(InputAction::Dash) && !m_isDashing
		&& m_dashCooldownTimer <= 0.0f
		&& !m_isDashing)
	{
		// 方向を保存して、フラグとタイマーをセット
		if (axis.x != 0.0f || axis.y != 0.0f)
		{
			m_dashDirection.x = axis.x;
			m_dashDirection.y = axis.y;
		}
		else
		{
			// 入力がない場合は、現在の向きに沿ってダッシュする
			const auto forward = GetForward();
			m_dashDirection = { forward.x, forward.z };
		}

		m_isDashing = true;
		m_dashTimer = PLAYER_DASH_DURATION;
	}

	if (m_isDashing)
	{
		// ダッシュ処理
		UpdateDash(deltaTime);

	}
	else
	{
		// 通常移動処理
		// 入力方向の横をX、縦をZに対応
		m_transform.Translate({
			axis.x * m_moveSpeed * deltaTime,
			0.0f,
			axis.y * m_moveSpeed * deltaTime
			});
	}
}

void Player::UpdateAim(
	const DirectX::XMFLOAT3& target)
{
	const auto playerPos = m_transform.GetPos();

	const float dx = target.x - playerPos.x;
	const float dz = target.z - playerPos.z;

	// 中心では最後の向きを維持する
	if (dx * dx + dz * dz < 0.0001f)
	{
		return;
	}

	m_aimYaw = std::atan2(dx, dz);

	m_transform.SetRotation(
		0.0f,
		m_aimYaw + m_modelYawOffset,
		0.0f);
}

void Player::UpdateFire(float deltaTime)
{
	auto& input = InputManager::Instance();

	if (m_fireTimer > 0.0f)
	{
		m_fireTimer -= deltaTime;
	}

	if (m_fireTimer > 0.0f)
	{
		return;
	}

	if (!input.IsPress(InputAction::Fire))
	{
		return;
	}

	if (!m_weapon.IsValid())
	{
		return;
	}

	const bool fired = m_weapon.CreateShots(
		m_transform.GetPos(),
		GetForward(),
		m_pendingShots);

	if (fired)
	{
		m_fireTimer =
			m_weapon.GetStats().fireInterval;
	}
}

void Player::UpdateDash(float deltaTime)
{
	m_dashTimer -= deltaTime;
	if (m_dashTimer <= 0.0f)
	{
		m_isDashing = false;
		m_dashCooldownTimer = PLAYER_DASH_COOLDOWN;
	}
	else
	{
		// ダッシュ中の移動処理
		const float length = std::sqrt(
			m_dashDirection.x * m_dashDirection.x +
			m_dashDirection.y * m_dashDirection.y);
		if (length > 0.0001f)
		{
			const float dx = m_dashDirection.x / length;
			const float dz = m_dashDirection.y / length;
			m_transform.Translate({
				dx * m_dashSpeed * deltaTime,
				0.0f,
				dz * m_dashSpeed * deltaTime
				});
		}
	}
}

void Player::Draw(const Camera& camera)
{
	// 無敵中は点滅させる
	if (m_invincibleTimer > 0.0f &&
			static_cast<int>(m_invincibleTimer /0.08f) % 2 == 0)
	{
		return;
	}

	m_renderer.Draw(m_transform, camera);
}

#ifdef _DEBUG
void Player::DrawDebug(const Camera& camera)
{
	DirectX::XMFLOAT4X4 world;
	DirectX::XMStoreFloat4x4(&world, DirectX::XMMatrixIdentity());
	Geometory::SetWorld(world);
	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());

	const auto pos = m_transform.GetPos();
	const auto forward = GetForward();
	Geometory::AddLine(
		{ pos.x,pos.y + 0.5f,pos.z },
		{ pos.x + forward.x * 3.0f,pos.y + 0.5f,pos.z + forward.z * 3.0f },
		{ 1.0f,0.0f,0.0f,1.0f });
	Geometory::DrawLines();
}
#endif

const Transform& Player::GetTransform() const
{
	return m_transform;
}

DirectX::XMFLOAT3 Player::GetForward() const
{
	return { std::sin(m_aimYaw),
			 0.0f,
			 std::cos(m_aimYaw) };
}

void Player::SetPosition(const DirectX::XMFLOAT3& pos)
{
	m_transform.SetPos(pos);
}

const WeaponInstance&
Player::GetEquipmentWeapon() const
{
	return m_weapon;
}

bool Player::EquipWeapon(
	const WeaponInstance& weapon)
{
	if (!weapon.IsValid())
	{
		return false;
	}

	m_weapon = weapon;

	// 交換によって射撃待ち時間を飛ばせないようにする
	const float interval =
		m_weapon.GetStats().fireInterval;

	if (m_fireTimer < interval)
	{
		m_fireTimer = interval;
	}

	return true;
}

Health& Player::GetHealth()
{
	return m_health;
}

const Health& Player::GetHealth() const
{
	return m_health;
}

bool Player::TakeDamage(float damage)
{
	if (IsInvincible() || damage <= 0.0f || m_health.IsDead()) return false;

	m_health.TakeDamage(damage);
	m_invincibleTimer = PLAYER_INVINCIBLE_TIME;
	return true;
}

bool Player::IsInvincible() const
{
	return m_invincibleTimer > 0.0f || m_isDashing;
}

bool Player::IsDashing() const
{
	return m_isDashing;
}

float Player::GetRadius() const
{
	return m_radius;
}

std::vector<ShotRequest> Player::TakeShots()
{
	std::vector<ShotRequest> shots = std::move(m_pendingShots);
	m_pendingShots.clear();

	return shots;
}

void Player::ClearShotRequests()
{
	m_pendingShots.clear();
}