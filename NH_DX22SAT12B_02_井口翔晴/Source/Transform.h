#pragma once
#include <DirectXMath.h>

class Transform
{
public:
	Transform();

	// 位置、ワールド座標
	void SetPos(const DirectX::XMFLOAT3& pos);
	void SetPos(float x, float y, float z);
	DirectX::XMFLOAT3 GetPos() const;

	void Translate(const DirectX::XMFLOAT3& offset);

	// 回転：ラジアン x = ピッチ、y = ヨー、z = ロール
	void SetRotation(const DirectX::XMFLOAT3& rotation);
	void SetRotation(float x, float y, float z);
	DirectX::XMFLOAT3 GetRotation() const;

	void Rotate(const DirectX::XMFLOAT3& offset);

	// 拡縮:1.0fが等倍
	void SetScale(const DirectX::XMFLOAT3& scale);
	void SetScale(float x, float y, float z);
	void SetScale(float scale);
	DirectX::XMFLOAT3 GetScale() const;

	//転置していないワールド行列を取得
	DirectX::XMMATRIX GetWorldMatrix() const;

	void Reset();

private:
	DirectX::XMFLOAT3 m_pos;
	DirectX::XMFLOAT3 m_rotation;
	DirectX::XMFLOAT3 m_scale;
};