#include "Camera.h"
#include <cmath>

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

bool Camera::ScreenToGround(const DirectX::XMFLOAT2& screenPos, const DirectX::XMFLOAT2& viewportSize, float groundY, DirectX::XMFLOAT3& worldPos) const
{

	if(viewportSize.x <= 0.0f || viewportSize.y <= 0.0f)	return false;

	// 座標変換に転置前の行列を使う
	const DirectX::XMFLOAT4X4 viewData = GetViewMatrix(false);
	const DirectX::XMFLOAT4X4 projData = GetProjectionMatrix(false);

	const DirectX::XMMATRIX view = DirectX::XMLoadFloat4x4(&viewData);
	const DirectX::XMMATRIX proj = DirectX::XMLoadFloat4x4(&projData);
	const DirectX::XMMATRIX world = DirectX::XMMatrixIdentity();

	// カーソルを通る線上の近い点と遠い点を求める
	const DirectX::XMVECTOR nearPoint = DirectX::XMVector3Unproject(
	DirectX::XMVectorSet(screenPos.x,screenPos.y,0.0f,1.0f),
		0.0f,0.0f,viewportSize.x,viewportSize.y,
		0.0f,1.0f,
		proj,view,world);

	const DirectX::XMVECTOR farPoint = DirectX::XMVector3Unproject(
		DirectX::XMVectorSet(screenPos.x, screenPos.y, 1.0f, 1.0f),
		0.0f, 0.0f, viewportSize.x, viewportSize.y,
		0.0f, 1.0f,
		proj, view, world);

	const DirectX::XMVECTOR direction = DirectX::XMVectorSubtract( farPoint, nearPoint );
	const float directionY = DirectX::XMVectorGetY(direction);

	// 線が地面と平行な場合は交点が無いのでfalseを返す
	if (std::fabs(directionY) < 0.00001f)	return false;

	const float t =
		(groundY - DirectX::XMVectorGetY(nearPoint)) / directionY;

	if (t < 0.0f)	return false;

	const DirectX::XMVECTOR intersection =
		DirectX::XMVectorAdd(
			nearPoint,
			DirectX::XMVectorScale(direction, t));

	DirectX::XMStoreFloat3(&worldPos, intersection);

	return true;
}


