#pragma once
#include "Scene.h"
#include "MenuRenderer.h"

class SceneBuildSelect final:
    public Scene
{
public:
    SceneBuildSelect();

    void Update() override;
    void Draw() override;

private:
    MenuRenderer m_renderer;

    int m_selectedIndex = 0;
};

