#include "Camera.h"

Camera::Camera()
:m_pos(0.0f, 0.0f, -5.0f)
,m_look(0.0f, 0.0f, 0.0f)
,m_up(0.0f, 1.0f, 0.0f)
, m_fovy(DirectX::XMConvertToRadians(90.0f))
, m_aspect(static_cast<float>(SCREEN_WIDTH) / static_cast<float>(SCREEN_HEIGHT))
, m_near(CMETER(30.0f))
, m_far(METER(100.0f))
{}

Camera::~Camera()
{
}

DirectX::XMFLOAT4X4 Camera::GetViewMatrix(bool transpose) const
{
	//ビュー変換行列の取得
	DirectX::XMMATRIX view;
	view = DirectX::XMMatrixLookAtLH(
		DirectX::XMVectorSet(m_pos.x,  m_pos.y,  m_pos.z,  0.0f),
		DirectX::XMVectorSet(m_look.x, m_look.y, m_look.z, 0.0f),
		DirectX::XMVectorSet(m_up.x,   m_up.y,   m_up.z,   0.0f)
	);

	if (transpose)
	{
		view = DirectX::XMMatrixTranspose(view);
	}

	//読み取りデータに変換
	DirectX::XMFLOAT4X4 mat;
	DirectX::XMStoreFloat4x4(&mat, view);

	//行列を返す
	return mat;
}

DirectX::XMFLOAT4X4 Camera::GetProjectionMatrix(bool transpose) const
{
	//プロジェクション変換行列の作成
	DirectX::XMMATRIX proj;
	//平行投影
	const float viewHeight = 10.0f;
	const float viewWidth = viewHeight * m_aspect;
	proj = DirectX::XMMatrixOrthographicLH(
		viewWidth, 
		viewHeight, 
		m_near, 
		m_far);

	//proj = DirectX::XMMatrixPerspectiveFovLH(
	//	m_fovy,
	//	m_aspect,
	//	m_near,
	//	m_far
	//);

	if (transpose)
	{
		proj = DirectX::XMMatrixTranspose(proj);
	}

	//読み取りデータに変換
	DirectX::XMFLOAT4X4 mat;
	DirectX::XMStoreFloat4x4(&mat, proj);

	return mat;
}

DirectX::XMFLOAT3 Camera::GetPos() const
{
	return m_pos;
}

DirectX::XMFLOAT3 Camera::GetLook() const
{
	return m_look;
}


