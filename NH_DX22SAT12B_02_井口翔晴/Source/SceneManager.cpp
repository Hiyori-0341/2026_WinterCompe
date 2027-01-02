#include "SceneManager.h"
#include "SceneGame.h"
#include "SceneTitle.h"
#include "SceneGameOver.h"
#include "SceneResult.h"
#include "SceneBuildSelect.h"
#include "SceneTown.h"  
#include "SceneQuest.h"
#include "SceneShop.h"
#include "SaveSystem.h"
#include "SuspendSystem.h"
#include "SceneWarehouse.h"

SceneManager& SceneManager::Instance() { static SceneManager instance; return instance; }

bool SceneManager::Init()
{
    Shutdown();

    m_gameSession.Reset();
    m_resumeData.reset();
    m_runStartConfig = {};
    m_runResult = {};

    if (!m_fade.Init()) return false;
    m_scene = CreateScene(SceneType::Title);
    return m_scene != nullptr;
}
std::unique_ptr<Scene> SceneManager::CreateScene(SceneType type)
{
    if (type == SceneType::Game)
    {
        if (!m_resumeData) return std::make_unique<SceneGame>(m_runStartConfig);
        auto data = std::move(m_resumeData);
        auto game = std::make_unique<SceneGame>(m_runStartConfig, false);
        std::string error;
        if (SuspendSystem::Restore(*game, *data, error)
            && SuspendSystem::Remove(error) && m_gameSession.BeginRun())
            return game;
        MessageBoxA(nullptr, error.c_str(), "Cannot resume exploration", MB_OK | MB_ICONERROR);
        return std::make_unique<SceneTitle>();
    }
    if (type == SceneType::GameOver)    return std::make_unique<SceneGameOver>();
	if (type == SceneType::Result)      return std::make_unique<SceneResult>();
	if (type == SceneType::BuildSelect) return std::make_unique<SceneBuildSelect>();
	if (type == SceneType::Town)        return std::make_unique<SceneTown>();
	if (type == SceneType::Warehouse)   return std::make_unique<SceneWarehouse>();
	if (type == SceneType::Quest)       return std::make_unique<SceneQuest>();
    if (type == SceneType::Shop) return std::make_unique<SceneShop>();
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
    SaveGame();
}

const RunResult& SceneManager::GetRunResult() const
{
	return m_runResult;
}

bool SceneManager::RequestStartRun(
    const RunStartConfig& config)
{
    if (m_transition != Transition::None)
    {
        return false;
    }

    if (!FindWeaponData(config.initialWeapon))
    {
        return false;
    }

    if (config.initialEmergencyPotionCount < 0)
    {
        return false;
    }

    // configがm_runStartConfig自身を参照していても
    // 安全なように、先にコピーする
    RunStartConfig nextConfig = config;

    nextConfig.questIDs =
        m_gameSession.GetQuestBook()
        .GetActiveQuestIDs();

    // 持ち込み品は、現在の地上の持ち物から決める
    nextConfig.initialInventory =
        m_gameSession.GetTownInventory();

    nextConfig.initialInventory
        .RemoveExpiredAfterRun();

    // 持ち込み品＋初期配布品が上限内か確認する
    Inventory prepared =
        nextConfig.initialInventory;

    if (nextConfig.initialEmergencyPotionCount > 0)
    {
        const bool added = prepared.AddConsumable(
            ConsumableID::EmergencyHealingPotion,
            nextConfig.initialEmergencyPotionCount);

        if (!added)
        {
            return false;
        }
    }

    // 検証に成功してから、地上側の品を移す
    if (!m_gameSession.BeginRun())
    {
        return false;
    }

    m_runStartConfig = nextConfig;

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
    if (!m_gameSession.IsBuildUnlocked(id))
    {
        return false;
    }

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

    const bool success = m_gameSession.SelectBuild(id);
    if (success) SaveGame();
    return success;
}

bool SceneManager::AcceptQuest(QuestInstanceID id)
{
    if (m_transition != Transition::None)
    {
        return false;
    }

    const bool success = m_gameSession.AcceptQuest(id);
    if (success) SaveGame();
    return success;
}

bool SceneManager::DepositItem(
    const InventoryItem& item)
{
    if (m_transition != Transition::None)
    {
        return false;
    }

    const bool success = m_gameSession.DepositItem(item, 1);
    if (success) SaveGame();
    return success;
}

bool SceneManager::WithdrawItem(
    const InventoryItem& item)
{
    if (m_transition != Transition::None)
    {
        return false;
    }

    const bool success = m_gameSession.WithdrawItem(item, 1);
    if (success) SaveGame();
    return success;
}

QuestReportResult SceneManager::ReportQuest(
    QuestInstanceID id)
{
    if (m_transition != Transition::None)
    {
        return QuestReportResult::Busy;
    }

    const auto result = m_gameSession.ReportQuest(id);
    if (result == QuestReportResult::Success) SaveGame();
    return result;
}
BuildUnlockResult SceneManager::UnlockBuild(BuildID id)
{
    if (m_transition != Transition::None)
    {
        return BuildUnlockResult::Busy;
    }
    const auto result = m_gameSession.UnlockBuild(id);
    if (result == BuildUnlockResult::Success) SaveGame();
    return result;
}

bool SceneManager::SaveGame()
{
    std::string error;
    if (SaveSystem::Save(m_gameSession, error)) return true;
    MessageBoxA(nullptr, error.c_str(), "Save failed - progress is not saved", MB_OK | MB_ICONERROR);
    return false;
}

bool SceneManager::NewGame()
{
    if (m_transition != Transition::None) return false;
    GameSession next;
    next.Reset();
    std::string error;
    if (!SuspendSystem::Remove(error))
    {
        MessageBoxA(nullptr, error.c_str(), "Cannot discard suspend data", MB_OK | MB_ICONERROR);
        return false;
    }
    if (!SaveSystem::Save(next, error))
    {
        MessageBoxA(nullptr, error.c_str(), "Cannot start a new game", MB_OK | MB_ICONERROR);
        return false;
    }
    m_gameSession = std::move(next);
    m_runStartConfig = {};
    m_runResult = {};
    RequestChange(SceneType::Town);
    return true;
}

bool SceneManager::ContinueGame()
{
    if (m_transition != Transition::None) return false;
    std::string error;
    GameSession next; next.Reset();
    if (!SaveSystem::Load(next, error) || !SuspendSystem::Remove(error))
    {
        MessageBoxA(nullptr, error.c_str(), "Load failed - save file was not changed", MB_OK | MB_ICONERROR);
        return false;
    }
    m_gameSession = std::move(next);
    m_resumeData.reset();
    m_runStartConfig = {};
    m_runResult = {};
    RequestChange(SceneType::Town);
    return true;
}

bool SceneManager::SuspendGame(const SceneGame& game)
{
    if (m_transition != Transition::None) return false;
    std::string error;
    if (!SuspendSystem::Save(game, m_gameSession, error))
    {
        MessageBoxA(nullptr, error.c_str(), "Suspend failed - exploration can continue", MB_OK | MB_ICONERROR);
        return false;
    }
    RequestChange(SceneType::Title);
    return true;
}

bool SceneManager::ResumeGame()
{
    if (m_transition != Transition::None) return false;
    auto data = std::make_shared<SuspendData>();
    GameSession next; next.Reset();
    std::string error;
    if (!SuspendSystem::Read(*data, error) || !SaveSystem::Deserialize(next, data->session, error))
    {
        MessageBoxA(nullptr, error.c_str(), "Suspend load failed - file was not changed", MB_OK | MB_ICONERROR);
        return false;
    }
    m_gameSession = std::move(next);
    m_runStartConfig = {};
    m_runStartConfig.initialWeapon = static_cast<WeaponID>(data->baseWeapon.id);
    m_runStartConfig.initialEmergencyPotionCount = 0;
    m_runResult = {};
    m_resumeData = std::move(data);
    RequestChange(SceneType::Game);
    return true;
}
