#include "SceneTown.h"

#include "BuildData.h"
#include "InputManager.h"
#include "SceneManager.h"

#include <iterator>
#include <string>

namespace
{
    enum class TownAction
    {
        BuildSelect,
        AcceptQuest,
        Depart,
		Warehouse,
        Title,
    };

    struct Entry
    {
        const char* label;
        TownAction action;
    };

    const Entry ENTRIES[] = {
        { u8"探索へ出発", TownAction::Depart },
        { u8"開始ビルドを選ぶ", TownAction::BuildSelect },
        { u8"倉庫", TownAction::Warehouse },
        { u8"クエストを受注", TownAction::AcceptQuest },
        { u8"タイトルへ戻る", TownAction::Title },
    };
}

SceneTown::SceneTown()
{
    if (!m_renderer.Init())
    {
        MessageBoxA(
            nullptr,
            "地上画面の初期化に失敗",
            "Error",
            MB_OK);
    }
}

void SceneTown::Update()
{
    auto& input = InputManager::Instance();
    auto& manager = SceneManager::Instance();

    if (input.IsTrigger(InputAction::Cancel))
    {
        manager.RequestChange(SceneType::Title);
        return;
    }

    if (!m_renderer.IsReady())
    {
        return;
    }

    if (input.IsTrigger(InputAction::Decide))
    {
        const TownAction action =
            ENTRIES[m_selectedIndex].action;

        switch (action)
        {
        case TownAction::BuildSelect:
            manager.RequestChange(SceneType::BuildSelect);
            break;

        case TownAction::Depart:
        {
            const BuildID id =
                manager.GetGameSession().GetSelectedBuild();

            if (!manager.RequestStartBuild(id, 12345u))
            {
                MessageBoxA(
                    nullptr,
                    "出発できません。持ち物の空き容量などを確認してください。",
                    "出発",
                    MB_OK);
            }
            break;
        }

        case TownAction::Title:
            manager.RequestChange(SceneType::Title);
            break;

        case TownAction::AcceptQuest:
            manager.AcceptQuest(
                QuestID::NormalEnemyHunt);
            break;

        case TownAction::Warehouse:
            manager.RequestChange(SceneType::Warehouse);
            break;
        }


        return;
    }

    const bool up =
        input.IsRepeat(InputAction::Up);

    const bool down =
        input.IsRepeat(InputAction::Down);

    if (up != down)
    {
        const int count =
            static_cast<int>(std::size(ENTRIES));

        const int step = up ? -1 : 1;

        m_selectedIndex =
            (m_selectedIndex + step + count) % count;
    }
}

void SceneTown::Draw()
{
    if (!m_renderer.IsReady())
    {
        return;
    }

    m_renderer.BeginWindow();

    m_renderer.DrawPanel({
        180.0f, 130.0f, 920.0f, 460.0f
        });

    m_renderer.DrawLabel(
        u8"地上",
        { 220.0f, 160.0f },
        28);

	// 選択肢の表示
    const int count =
        static_cast<int>(std::size(ENTRIES));

    for (int i = 0; i < count; ++i)
    {
        const float y =
            240.0f + 60.0f * static_cast<float>(i);

        if (i == m_selectedIndex)
        {
            m_renderer.DrawCursor({
                220.0f, y + 4.0f, 16.0f, 16.0f
                });
        }

        m_renderer.DrawLabel(
            ENTRIES[i].label,
            { 260.0f, y });
    }

	// 選択中のビルドの表示
    const BuildID id =
        SceneManager::Instance()
        .GetGameSession()
        .GetSelectedBuild();

    const auto* build = FindBuildData(id);

    if (build)
    {
        m_renderer.DrawLabel(
            u8"選択中の開始ビルド",
            { 640.0f, 220.0f },
            22);

        m_renderer.DrawLabel(
            build->name,
            { 640.0f, 260.0f },
            26);

        const auto* weapon =
            FindWeaponData(build->initialWeapon);

        if (weapon)
        {
            m_renderer.DrawLabel(
                std::string(u8"武器: ") + weapon->name,
                { 640.0f, 320.0f },
                20);
        }

        m_renderer.DrawLabel(
            std::string(u8"応急回復薬: ")
            + std::to_string(build->emergencyPotionCount)
            + u8"個",
            { 640.0f, 360.0f },
            20);
    }

	// クエストの表示
    const auto& quest =
        SceneManager::Instance()
        .GetGameSession()
        .GetQuestProgress();

    const auto* questData =
        FindQuestData(quest.id);

    if (questData)
    {
        const char* stateText = u8"未受注";

        switch (quest.state)
        {
        case QuestState::NotAccepted:
            stateText = u8"未受注";
            break;

        case QuestState::Accepted:
            stateText = u8"受注中";
            break;

        case QuestState::Completed:
            stateText = u8"達成";
            break;
        }

        m_renderer.DrawLabel(
            std::string(u8"クエスト: ") + stateText,
            { 640.0f, 420.0f },
            20);

        m_renderer.DrawLabel(
            questData->name,
            { 640.0f, 450.0f },
            20);

        m_renderer.DrawLabel(
            std::to_string(quest.progress)
            + " / "
            + std::to_string(questData->requiredKills),
            { 640.0f, 480.0f },
            20);
    }

	// 持ち物の表示
    const auto& bag =
        SceneManager::Instance()
        .GetGameSession()
        .GetTownInventory();

    m_renderer.DrawLabel(
        std::string(u8"持ち物: ")
        + std::to_string(bag.GetTotalItemCount())
        + " / "
        + std::to_string(bag.GetCapacity()),
        { 640.0f, 390.0f },
        18);

    m_renderer.DrawLabel(
        u8"上下: 選択    Enter / A: 決定    Esc / B: タイトル",
        { 220.0f, 540.0f },
        18);

    m_renderer.EndWindow();
}