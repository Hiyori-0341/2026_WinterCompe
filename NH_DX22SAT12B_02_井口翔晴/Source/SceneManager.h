#pragma once
#include <memory>
#include "Scene.h"
#include "SceneFade.h"
#include "RunResult.h"

enum class SceneType { Title, Game, GameOver, Result };

class SceneManager
{
public:
    static SceneManager& Instance();
    bool Init();
    void Shutdown();
    void RequestChange(SceneType type);
    void Update();
    void Draw();

    void SetRunResult(const RunResult& result);
    const RunResult& GetRunResult() const;

private:
    std::unique_ptr<Scene> CreateScene(SceneType type);
    std::unique_ptr<Scene> m_scene;
    SceneFade m_fade;
    enum class Transition { None, Out, In };
    Transition m_transition = Transition::None;
    SceneType m_next = SceneType::Title;

	RunResult m_runResult;
};
