#include "GameCamera.h"

GameCamera::GameCamera()
	: m_targetPos({0.0f,0.0f,0.0f})
	, m_offset({0.0f,8.0f,-10.0f})
{
	m_up = { 0.0f,1.0f,0.0f };
	m_near = 1.0f;
	m_far = 100.0f;

	Update();
}

void GameCamera::SetTargetPos(const DirectX::XMFLOAT3& pos)
{
	m_targetPos = pos;
}

void GameCamera::Update()
{
	m_look = m_targetPos;

	m_pos = {
		m_targetPos.x + m_offset.x,
		m_targetPos.y + m_offset.y,
		m_targetPos.z + m_offset.z
	};
}

void GameCamera::SetOffset(const DirectX::XMFLOAT3& offset)
{
	m_offset = offset;
}

const DirectX::XMFLOAT3& GameCamera::GetOffset() const
{
	return m_offset;
}
