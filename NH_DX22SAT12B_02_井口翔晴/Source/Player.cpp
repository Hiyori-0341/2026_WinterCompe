#include "Player.h"
#include "InputManager.h"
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

	// “ü—Í•ûŒü‚Ì‰¡‚ðXAc‚ðZ‚É‘Î‰ž
	m_transform.Translate({
		axis.x * m_moveSpeed * deltaTime,
		0.0f,
		axis.y * m_moveSpeed * deltaTime
		});

	// ƒ‚ƒfƒ‹‚Ì³–Ê‚ª{Z‚Ìê‡AˆÚ“®•ûŒü‚ÖŒü‚¯‚é
	if (axis.x * axis.x + axis.y * axis.y > 0.0001f)
	{
		m_transform.SetRotation(
			0.0f,
			std::atan2(axis.x, axis.y),
			0.0f
		);
	}

	if (input.IsTrigger(InputAction::Reset))
	{
		m_transform.Reset();
	}
}

void Player::Draw(const Camera& camera)
{
	m_renderer.Draw(m_transform, camera);
}

const Transform& Player::GetTransform() const
{
	return m_transform;
}