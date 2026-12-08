#include "Player.h"
#include "InputManager.h"
#include "Camera.h"
#include "Defines.h"
#include <cmath>

Player::Player()
	: m_transform()
	, m_renderer()
	, m_moveSpeed(3.0f)
{}

Player::~Player()
{}

bool Player::Init()
{
	m_transform.Reset();

	return m_renderer.Load(
		ASSET("Model/heart_teamRed.fbx"));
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

	if (input.IsTrigger(InputAction::Reset))
	{
		m_transform.Reset();
	}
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
	const float yaw = std::atan2(dx, dz);	

	m_transform.SetRotation(0.0f, yaw, 0.0f);
}

void Player::Draw(const Camera& camera)
{
	m_renderer.Draw(m_transform, camera);
}

const Transform& Player::GetTransform() const
{
	return m_transform;
}