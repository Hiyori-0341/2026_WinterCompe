#pragma once
#include "Scene.h"
#include "MenuRenderer.h"
class SceneTitle final : public Scene
{
public:
    SceneTitle();
    void Update() override;
    void Draw() override;
private:
    enum class Stage { Prompt, Menu, ConfirmNew };
    MenuRenderer m_renderer;
    Stage m_stage = Stage::Prompt;
    bool m_hasSave = false;
    bool m_confirmYes = false;
    int m_selectedIndex = 0;
    float m_elapsed = 0;
};
