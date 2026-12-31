#pragma once

#include <string>
#include "Scene.h"
#include "MenuRenderer.h"

class SceneQuest final : public Scene
{
public:
    SceneQuest();
    void Update() override;
    void Draw() override;

private:
    static constexpr int QUESTS_PER_PAGE = 5;

    void MoveSelection(int step, int count);
    void ChangePage(int step, int count);
    void Decide();

    MenuRenderer m_renderer;
    int m_selectedIndex = 0;
    std::string m_message;
};
