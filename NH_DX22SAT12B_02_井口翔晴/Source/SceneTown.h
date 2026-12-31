#pragma once

#include "Scene.h"
#include "MenuRenderer.h"

class SceneTown final : public Scene
{
public:
    SceneTown();

    void Update() override;
    void Draw() override;

private:
    MenuRenderer m_renderer;
    int m_selectedIndex = 0;
};