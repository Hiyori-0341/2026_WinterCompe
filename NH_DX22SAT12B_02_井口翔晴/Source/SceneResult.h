#pragma once
#include "Scene.h"
#include "Texture.h"
#include "UIBase.h"
#include "RunResult.h"

class SceneResult : public Scene
{
public:
	SceneResult();
	void Update() override;
	void Draw() override;

private:
	class Panel : public UIBase
	{
	public:
		void Update(float deltaTime) override {}
		void Draw() override {}
	} m_panel;

	Texture m_white;
	RunResult m_result;
	float m_elapsed;


};