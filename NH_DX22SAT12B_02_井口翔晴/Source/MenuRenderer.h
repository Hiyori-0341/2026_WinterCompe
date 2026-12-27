#pragma once
#include <string>
#include <DirectXMath.h>
#include "Texture.h"
#include "UIBase.h"

struct MenuRect
{
	float x;
	float y;
	float width;
	float height;
};

class MenuRenderer
{
public:
	MenuRenderer() = default;

	// ÉRÉsÅ[ã÷é~
	MenuRenderer(const MenuRenderer&) = delete;
	MenuRenderer& operator=(const MenuRenderer&) = delete;

	bool Init();
	bool IsReady() const;

	void BeginWindow();
	void EndWindow();
	void DrawPanel(const MenuRect& rect);
	void DrawCursor(const MenuRect& rect);
	void DrawLabel(
		const std::string& label,
		const DirectX::XMFLOAT2& pos,
		int fontSize = 24);

private:
	void DrawRect(
		const MenuRect& rect,
		const DirectX::XMFLOAT4& color);

	class Quad final :public UIBase
	{
	public:
		void Update(float deltaTime) override {}
		void Draw() override {}
	};

	Texture m_white;
	Quad m_quad;
	bool m_isReady = false;
};