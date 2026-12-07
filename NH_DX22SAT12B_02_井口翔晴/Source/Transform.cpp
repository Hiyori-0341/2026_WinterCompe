#include "Transform.h"

Transform::Transform() 
	: m_pos(0.0f, 0.0f, 0.0f)
	, m_rotation(0.0f, 0.0f, 0.0f)
	, m_scale(1.0f, 1.0f, 1.0f) 
{}

void Transform::SetPos(const DirectX::XMFLOAT3& pos) 
{
	m_pos = pos;
}

void Transform::SetPos(float x, float y, float z) 
{
	m_pos = DirectX::XMFLOAT3(x, y, z);
}

DirectX::XMFLOAT3 Transform::GetPos() const 
{
	return m_pos;
}

void Transform::Translate(const DirectX::XMFLOAT3& offset) 
{
	m_pos.x += offset.x;
	m_pos.y += offset.y;
	m_pos.z += offset.z;
}

void Transform::SetRotation(const DirectX::XMFLOAT3& rotation) 
{
	m_rotation = rotation;
}

void Transform::SetRotation(float x, float y, float z) 
{
	m_rotation = DirectX::XMFLOAT3(x, y, z);
}

DirectX::XMFLOAT3 Transform::GetRotation() const 
{
	return m_rotation;
}

void Transform::Rotate(const DirectX::XMFLOAT3& offset) 
{
	m_rotation.x += offset.x;
	m_rotation.y += offset.y;
	m_rotation.z += offset.z;
}

void Transform::SetScale(const DirectX::XMFLOAT3& scale) 
{
	m_scale = scale;
}

void Transform::SetScale(float x, float y, float z) 
{
	m_scale = DirectX::XMFLOAT3(x, y, z);
}

void Transform::SetScale(float scale) 
{
	m_scale = DirectX::XMFLOAT3(scale, scale, scale);
}

DirectX::XMFLOAT3 Transform::GetScale() const 
{
	return m_scale;
}

DirectX::XMMATRIX Transform::GetWorldMatrix() const 
{
	using namespace DirectX;

	return XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z) *
		XMMatrixRotationRollPitchYaw(m_rotation.x, m_rotation.y, m_rotation.z) *
		XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z);
}

void Transform::Reset() 
{
	m_pos = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);
	m_rotation = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f);
	m_scale = DirectX::XMFLOAT3(1.0f, 1.0f, 1.0f);
}