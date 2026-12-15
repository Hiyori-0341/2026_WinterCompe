#include "Player.h"
#include "InputManager.h"
#include "Camera.h"
#include "BulletManager.h"
#include "Defines.h"
#include <cmath>

#ifdef _DEBUG
#include "Geometory.h"
#endif

constexpr float PLAYER_MOVE_SPEED = 3.0f;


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
{}

Player::~Player()
{}

bool Player::Init()
{
	m_transform.Reset();

	return m_renderer.Load(
		(ASSET("Model/heart_teamRed.fbx")));
}

void Player::Update(float deltaTime)
{
	InputManager &input = InputManager::Instance();

	const Float2 axis = input.GetMoveAxis();

	// 入力方向の横をX、縦をZに対応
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

	// 現在の床の高さY = 0
	if (!camera.ScreenToGround(
		aim.pos, aim.vpSize, 0.0f, target))	return;

	const auto playerPos = m_transform.GetPos();

	const float dx = target.x - playerPos.x;
	const float dz = target.z - playerPos.z;

	// プレイヤーと照準が重なる場合は向きを維持する
	if (dx * dx + dz * dz < 0.0001f) return;

	// モデルの正面を+Zとして、Y軸の角度を計算する
	m_aimYaw = std::atan2(dx, dz);
	m_transform.SetRotation(
		0.0f,
		m_aimYaw + m_modelYawOffset,
		0.0f);
}

void Player::UpdateFire(float deltaTime, BulletManager& bullets)
{
	InputManager& input = InputManager::Instance();

	if (m_fireTimer > 0.0f) m_fireTimer -= deltaTime;
	if (m_fireTimer > 0.0f) return;
	if (!input.IsPress(InputAction::Fire)) return;

	constexpr float kMuzzleDistance = 0.5f;
	constexpr float kMuzzleHeight = 0.5f;

	const auto pos = m_transform.GetPos();
	const auto forward = GetForward();

	bullets.Spawn(
		{ pos.x + forward.x * kMuzzleDistance,
		  pos.y + kMuzzleHeight,
		  pos.z + forward.z * kMuzzleDistance },
		forward);

	m_fireTimer = m_fireInterval;
}

void Player::Draw(const Camera& camera)
{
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

float Player::GetRadius() const
{
	return m_radius;
}
