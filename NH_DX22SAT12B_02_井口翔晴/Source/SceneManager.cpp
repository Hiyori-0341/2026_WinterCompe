#include "SceneManager.h"
#include "SceneGame.h"
#include "SceneTitle.h"
#include "SceneGameOver.h"
#include "SceneResult.h"

SceneManager& SceneManager::Instance() { static SceneManager instance; return instance; }

bool SceneManager::Init()
{
    Shutdown();
    if (!m_fade.Init()) return false;
    m_scene = CreateScene(SceneType::Title);
    return m_scene != nullptr;
}
std::unique_ptr<Scene> SceneManager::CreateScene(SceneType type)
{
    if (type == SceneType::Game)     return std::make_unique<SceneGame>();
    if (type == SceneType::GameOver) return std::make_unique<SceneGameOver>();
	if (type == SceneType::Result)   return std::make_unique<SceneResult>();
    return std::make_unique<SceneTitle>();
}
void SceneManager::Shutdown()
{
    m_scene.reset();
    m_fade.Uninit();
    m_transition = Transition::None;
}
void SceneManager::RequestChange(SceneType type)
{
    if (m_transition != Transition::None) return;
    m_next = type;
    m_transition = Transition::Out;
    m_fade.Start(0.35f, true);
}
void SceneManager::Update()
{
    if (m_transition != Transition::None) {
        m_fade.Update();
        if (m_fade.IsFinish()) {
            if (m_transition == Transition::Out) {
                m_scene = CreateScene(m_next);
                m_transition = Transition::In;
                m_fade.Start(0.35f, false);
            } else m_transition = Transition::None;
        }
        return;
    }
    if (m_scene) m_scene->RootUpdate();
}
void SceneManager::Draw()
{
    if (m_scene) m_scene->RootDraw();
    if (m_transition != Transition::None) m_fade.Draw();
}

void SceneManager::SetRunResult(const RunResult& result)
{
	m_runResult = result;
}

const RunResult& SceneManager::GetRunResult() const
{
	return m_runResult;
}
