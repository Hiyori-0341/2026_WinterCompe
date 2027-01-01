#pragma once
#include <string>
#include <vector>
#include "Scene.h"
#include "MenuRenderer.h"
#include "BuildData.h"

class SceneShop final : public Scene
{
public:
    SceneShop();
    void Update() override;
    void Draw() override;
private:
    enum class Page { Main, Builds, Confirm };
    void RefreshBuilds();
    MenuRenderer m_renderer;
    std::vector<BuildID> m_buildIDs;
    int m_selectedIndex = 0;
    Page m_page = Page::Main;
    bool m_confirmYes = false;
    std::string m_message;
};
