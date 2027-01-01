#pragma once
#include <vector>
#include "BuildData.h"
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

    std::vector<BuildID> m_buildIDs;
    int m_selectedIndex = 0;
};

