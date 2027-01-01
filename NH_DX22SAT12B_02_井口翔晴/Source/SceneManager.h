#pragma once
#include <memory>
#include "Scene.h"
#include "SceneFade.h"
#include "RunResult.h"
#include "RunStartConfig.h"
#include "GameSession.h"

class SceneGame;
struct SuspendData;

// ÉVÅ[ÉìÇÃéÌóﬁ
enum class SceneType
{
    Title,
    Town,
	Warehouse,
    BuildSelect,
    Quest,
    Shop,
    Game,
    GameOver,
    Result
};

class SceneManager
{
public:
    static SceneManager& Instance();
    bool Init();
    bool NewGame();
    bool ContinueGame();
    bool SaveGame();
    bool SuspendGame(const SceneGame& game);
    bool ResumeGame();
    void Shutdown();
    void RequestChange(SceneType type);
    void Update();
    void Draw();

    void SetRunResult(const RunResult& result);
    const RunResult& GetRunResult() const;

    bool RequestStartRun(const RunStartConfig& config);

    const RunStartConfig& GetRunStartConfig() const;

    const GameSession& GetGameSession() const;

    bool RequestStartBuild(
        BuildID id,
        unsigned int seed);

    bool SelectBuild(BuildID id);
    BuildUnlockResult UnlockBuild(BuildID id);
    bool AcceptQuest(QuestInstanceID id);

    bool DepositItem(const InventoryItem& item);
    bool WithdrawItem(const InventoryItem& item);

    QuestReportResult ReportQuest(
        QuestInstanceID id);
private:
    GameSession m_gameSession;
    std::shared_ptr<SuspendData> m_resumeData;

    std::unique_ptr<Scene> CreateScene(SceneType type);
    std::unique_ptr<Scene> m_scene;
    SceneFade m_fade;
    enum class Transition { None, Out, In };
    Transition m_transition = Transition::None;
    SceneType m_next = SceneType::Title;

	RunResult m_runResult;
    RunStartConfig m_runStartConfig{};
};
