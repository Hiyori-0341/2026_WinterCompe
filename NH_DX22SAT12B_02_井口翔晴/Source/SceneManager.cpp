#include "SceneManager.h"
#include "SceneGame.h"
#include "SceneTitle.h"
#include "SceneGameOver.h"
#include "SceneResult.h"
#include "SceneBuildSelect.h"
#include "SceneTown.h"  

SceneManager& SceneManager::Instance() { static SceneManager instance; return instance; }

bool SceneManager::Init()
{
    Shutdown();

    m_gameSession.Reset();
    m_runStartConfig = {};
    m_runResult = {};

    if (!m_fade.Init()) return false;
    m_scene = CreateScene(SceneType::Title);
    return m_scene != nullptr;
}
std::unique_ptr<Scene> SceneManager::CreateScene(SceneType type)
{
    if (type == SceneType::Game)        return std::make_unique<SceneGame>(m_runStartConfig);
    if (type == SceneType::GameOver)    return std::make_unique<SceneGameOver>();
	if (type == SceneType::Result)      return std::make_unique<SceneResult>();
	if (type == SceneType::BuildSelect) return std::make_unique<SceneBuildSelect>();
	if (type == SceneType::Town)        return std::make_unique<SceneTown>();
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

void SceneManager::SetRunResult(
    const RunResult& result)
{
    m_runResult = result;

    m_gameSession.ApplyRunResult(result);
}

const RunResult& SceneManager::GetRunResult() const
{
	return m_runResult;
}

bool SceneManager::RequestStartRun(
    const RunStartConfig& config)
{
    // 遷移中に設定だけ書き換わることを防ぐ
    if (m_transition != Transition::None)
    {
        return false;
    }

    // 無効な武器では探索を開始しない
    if (!FindWeaponData(config.initialWeapon))
    {
        return false;
    }

	// 回復薬の初期所持数が、インベントリの容量を超えていないかチェックする
    const Inventory emptyInventory{};

    if (config.initialEmergencyPotionCount < 0 ||
        config.initialEmergencyPotionCount >
        emptyInventory.GetCapacity())
    {
        return false;
    }

    m_runStartConfig = config;

    // 呼び出し元の値ではなく、現在の受注状態を採用する
    m_runStartConfig.quest =
        m_gameSession.GetActiveQuestID();

    RequestChange(SceneType::Game);

    return true;
}

const RunStartConfig&
SceneManager::GetRunStartConfig() const
{
    return m_runStartConfig;
}

const GameSession&
SceneManager::GetGameSession() const
{
    return m_gameSession;
}

bool SceneManager::RequestStartBuild(
    BuildID id,
    unsigned int seed)
{
    const auto config =
        MakeRunStartConfig(id, seed);

    if (!config)
    {
        return false;
    }

    // 遷移中・無効な開始設定などの場合は、
    // 選択ビルドも変更しない
    if (!RequestStartRun(*config))
    {
        return false;
    }

    // MakeRunStartConfigで有効性を確認済み
    m_gameSession.SelectBuild(id);

    return true;
}

bool SceneManager::SelectBuild(BuildID id)
{
    if (m_transition != Transition::None)
    {
        return false;
    }

    return m_gameSession.SelectBuild(id);
}

bool SceneManager::AcceptQuest(QuestID id)
{
    if (m_transition != Transition::None)
    {
        return false;
    }

    return m_gameSession.AcceptQuest(id);
}