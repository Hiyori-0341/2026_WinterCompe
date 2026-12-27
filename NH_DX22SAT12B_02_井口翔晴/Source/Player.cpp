#include "Player.h"
#include "InputManager.h"
#include "Camera.h"
#include "Defines.h"
#include <cmath>

#ifdef _DEBUG
#include "Geometory.h"
#endif

constexpr float PLAYER_MOVE_SPEED = 3.0f;
constexpr float PLAYER_INVINCIBLE_TIME = 0.5f;	// ”í’eŒã‚Ì–³“GŽžŠÔ

Player::Player()
	: m_transform()
	, m_renderer()
	, m_aimYaw(0.0f)
	, m_modelYawOffset(0.0f)
	, m_fireTimer(0.0f)
	, m_fireInterval(0.15f)
	, m_moveSpeed(PLAYER_MOVE_SPEED)
	, m_health(100.0f)
	, m_radius(0.4f)
	, m_invincibleTimer(0.0f)
{}

Player::~Player()
{}

bool Player::Init()
{
	m_transform.Reset();

	return m_renderer.Load(
		(ASSET("Model/Player.fbx")));
}

void Player::Update(float deltaTime)
{
	if (m_invincibleTimer > 0.0f)
	{
		m_invincibleTimer -= deltaTime;
		if (m_invincibleTimer < 0.0f) m_invincibleTimer = 0.0f;
	}

	InputManager &input = InputManager::Instance();

	const Float2 axis = input.GetMoveAxis();

	// “ü—Í•ûŒü‚Ì‰¡‚ðXAc‚ðZ‚É‘Î‰ž
	m_transform.Translate({
		axis.x * m_moveSpeed * deltaTime,
		0.0f,
		axis.y * m_moveSpeed * deltaTime
		});
}

void Player::UpdateAim(const Camera& camera)
{
	const AimInput& aim = InputManager::Instance().GetAimInput();

	if (!aim.valid) return;

	DirectX::XMFLOAT3 target{};

	// Œ»Ý‚Ì°‚Ì‚‚³Y = 0
	if (!camera.ScreenToGround(
		aim.pos, aim.vpSize, 0.0f, target))	return;

	const auto playerPos = m_transform.GetPos();

	const float dx = target.x - playerPos.x;
	const float dz = target.z - playerPos.z;

	// ƒvƒŒƒCƒ„[‚ÆÆ€‚ªd‚È‚éê‡‚ÍŒü‚«‚ðˆÛŽ‚·‚é
	if (dx * dx + dz * dz < 0.0001f) return;

	// ƒ‚ƒfƒ‹‚Ì³–Ê‚ð+Z‚Æ‚µ‚ÄAYŽ²‚ÌŠp“x‚ðŒvŽZ‚·‚é
	m_aimYaw = std::atan2(dx, dz);
	m_transform.SetRotation(
		0.0f,
		m_aimYaw + m_modelYawOffset,
		0.0f);
}

void Player::UpdateFire(float deltaTime)
{
	InputManager& input = InputManager::Instance();

	if (m_fireTimer > 0.0f)
	{
		m_fireTimer -= deltaTime;
	}

	if (m_fireTimer > 0.0f)	return;
	if (!input.IsPress(InputAction::Fire)) return;

	constexpr float MUZZLE_DISTANCE = 0.5f;
	constexpr float MUZZLE_HEIGHT = 0.5f;
	constexpr float BULLET_DAMAGE = 1.0f;

	const auto pos = m_transform.GetPos();
	const auto forward = GetForward();

	ShotRequest shot{};
	shot.pos = {
		pos.x + forward.x * MUZZLE_DISTANCE,
		pos.y + MUZZLE_HEIGHT,
		pos.z + forward.z * MUZZLE_DISTANCE
	};

	shot.dir = forward;
	shot.damage = BULLET_DAMAGE;

	// ”­ŽËˆ—
	m_pendingShots.push_back(shot);

	m_fireTimer = m_fireInterval;
}

void Player::Draw(const Camera& camera)
{
	// –³“G’†‚Í“_–Å‚³‚¹‚é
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
	return m_invincibleTimer > 0.0f;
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