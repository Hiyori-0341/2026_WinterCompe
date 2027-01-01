#include "SceneBuildSelect.h"

#include "BuildData.h"
#include "InputManager.h"
#include "SceneManager.h"

#include <string>

SceneBuildSelect::SceneBuildSelect()
{
    const BuildID selected =
        SceneManager::Instance()
        .GetGameSession()
        .GetSelectedBuild();

    m_buildIDs = SceneManager::Instance().GetGameSession().GetUnlockedBuildIDs();
    for (std::size_t i = 0; i < m_buildIDs.size(); ++i)
    {
        if (m_buildIDs[i] == selected) m_selectedIndex = static_cast<int>(i);
    }

    if (!m_renderer.Init())
    {
        MessageBoxA(
            nullptr,
            "ビルド選択画面の初期化に失敗",
            "Error",
            MB_OK);
    }
}

void SceneBuildSelect::Update()
{
    auto& input = InputManager::Instance();

    if (input.IsTrigger(InputAction::Cancel))
    {
        SceneManager::Instance()
            .RequestChange(SceneType::Town);

        return;
    }

    if (!m_renderer.IsReady())
    {
        return;
    }

    if (m_buildIDs.empty()) return;

    if (input.IsTrigger(InputAction::Decide))
    {
        const BuildID id =
            m_buildIDs[m_selectedIndex];

        auto& manager = SceneManager::Instance();

        if (manager.SelectBuild(id))
        {
            manager.RequestChange(SceneType::Town);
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
            static_cast<int>(m_buildIDs.size());

        const int step = up ? -1 : 1;

        m_selectedIndex =
            (m_selectedIndex + step + count) % count;
    }
}

void SceneBuildSelect::Draw()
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
        u8"開始ビルドを選択",
        { 220.0f, 160.0f },
        28);

    const int count =
        static_cast<int>(m_buildIDs.size());

    for (int i = 0; i < count; ++i)
    {
        const auto* data =
            FindBuildData(m_buildIDs[i]);

        if (!data)
        {
            continue;
        }

        const float y =
            240.0f + 60.0f * static_cast<float>(i);

        if (i == m_selectedIndex)
        {
            m_renderer.DrawCursor({
                220.0f, y + 4.0f, 16.0f, 16.0f
                });
        }

        m_renderer.DrawLabel(
            data->name,
            { 260.0f, y });
    }

    const auto* selected = m_buildIDs.empty() ? nullptr
        : FindBuildData(m_buildIDs[m_selectedIndex]);

    if (selected)
    {
        m_renderer.DrawLabel(
            selected->description,
            { 600.0f, 240.0f },
            20);

        const auto* weapon =
            FindWeaponData(selected->initialWeapon);

        if (weapon)
        {
            m_renderer.DrawLabel(
                std::string(u8"初期武器: ")
                + weapon->name,
                { 600.0f, 300.0f },
                20);
        }

        m_renderer.DrawLabel(
            std::string(u8"回復薬: ")
            + std::to_string(
                selected->emergencyPotionCount)
            + u8"個",
            { 600.0f, 340.0f },
            20);
    }

    m_renderer.DrawLabel(
        u8"上下: 選択    Enter / A: 選択    Esc / B: 戻る",
        { 220.0f, 540.0f },
        20);

    m_renderer.EndWindow();
}