#pragma once
#include "Scene.h"
#include "Texture.h"
#include "UIBase.h"

class SceneTitle final : public Scene
{
public:
    SceneTitle();
    void Update() override;
    void Draw() override;
private:
    class Panel final : public UIBase {
    public:
        void Update(float) override {}
        void Draw() override {}
    } m_panel;
    Texture m_white;
    float m_elapsed = 0.0f;
};
