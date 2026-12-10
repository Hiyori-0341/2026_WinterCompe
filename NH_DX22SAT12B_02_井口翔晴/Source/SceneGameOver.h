#pragma once
#include "Scene.h"
#include "Texture.h"
#include "UIBase.h"

class SceneGameOver final : public Scene
{
public:
	SceneGameOver();

	void Update() override;
	void Draw() override;

private:
	class Panel final : public UIBase
	{
	public:
		void Update(float deltaTime) override {}
		void Draw() override {}
	} m_panel;

	Texture m_white;
	float m_elapsed = 0.0f;
};