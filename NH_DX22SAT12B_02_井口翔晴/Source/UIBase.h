#pragma once
#include <DirectXMath.h>

class Texture;

class UIBase
{
public:
	virtual ~UIBase() = default;

	virtual void Show();
	virtual void Hide();

	virtual void Update(float deltaTime) = 0;
	virtual void Draw() = 0;
	void DrawSprite(
		Texture& tex,
		DirectX::XMFLOAT2 pos,
		DirectX::XMFLOAT2 size,
		float alpha = 1.0f);
	void DrawSprite(
		Texture& tex,
		DirectX::XMFLOAT2 pos,
		DirectX::XMFLOAT2 size,
		const DirectX::XMFLOAT4& color);


	bool IsVisible() const;

protected:
	bool m_isVisible = true;
};
