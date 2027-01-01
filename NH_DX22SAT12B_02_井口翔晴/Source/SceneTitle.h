#pragma once
#include "Scene.h"
#include "MenuRenderer.h"
#include <vector>
class SceneTitle final : public Scene
{
public:
    SceneTitle();
    void Update() override;
    void Draw() override;
private:
    enum class Stage { Prompt, Menu, Confirm };
    enum class Command { Continue, Resume, NewGame, Quit };
    void RefreshCommands();
    void Execute(Command command);
    MenuRenderer m_renderer;
    Stage m_stage = Stage::Prompt;
    std::vector<Command> m_commands;
    Command m_pending = Command::NewGame;
    bool m_hasSave = false, m_hasSuspend = false, m_confirmYes = false;
    int m_selectedIndex = 0;
    float m_elapsed = 0;
};
