#include "SceneWarehouse.h"

#include "InputManager.h"
#include "SceneManager.h"

SceneWarehouse::SceneWarehouse()
{
    if (!m_renderer.Init())
    {
        MessageBoxA(
            nullptr,
            "倉庫画面の初期化に失敗",
            "Error",
            MB_OK);
    }
}

const Inventory& SceneWarehouse::GetSource() const
{
    const auto& session =
        SceneManager::Instance().GetGameSession();

    if (m_modeIndex == 0)
    {
        return session.GetTownInventory();
    }

    return session.GetWarehouse();
}

void SceneWarehouse::Update()
{
    auto& input = InputManager::Instance();
    auto& manager = SceneManager::Instance();

    if (input.IsTrigger(InputAction::Cancel))
    {
        if (m_browsing)
        {
            m_browsing = false;
            m_message.clear();
        }
        else
        {
            manager.RequestChange(SceneType::Town);
        }

        return;
    }

    if (!m_renderer.IsReady())
    {
        return;
    }

    const bool up =
        input.IsRepeat(InputAction::Up);

    const bool down =
        input.IsRepeat(InputAction::Down);

    if (!m_browsing)
    {
        if (input.IsTrigger(InputAction::Decide))
        {
            m_list.Open(GetSource());
            m_browsing = true;
            m_message.clear();
            return;
        }

        if (up != down)
        {
            m_modeIndex = 1 - m_modeIndex;
        }

        return;
    }

    if (input.IsTrigger(InputAction::Decide))
    {
        const auto selected =
            m_list.GetSelectedItem();

        if (!selected)
        {
            return;
        }

        const bool success =
            m_modeIndex == 0
            ? manager.DepositItem(*selected)
            : manager.WithdrawItem(*selected);

        if (success)
        {
            m_message =
                m_modeIndex == 0
                ? u8"1個あずけました"
                : u8"1個ひきだしました";

            m_list.Refresh(GetSource());
        }
        else
        {
            m_message =
                u8"移動できません。個数・空き容量を確認してください";
        }

        return;
    }

    const bool left =
        input.IsRepeat(InputAction::Left);

    const bool right =
        input.IsRepeat(InputAction::Right);

    if (left != right)
    {
        m_list.ChangePage(left ? -1 : 1);
        return;
    }

    if (up != down)
    {
        m_list.MoveSelection(up ? -1 : 1);
    }
}

void SceneWarehouse::Draw()
{
    if (!m_renderer.IsReady())
    {
        return;
    }

    m_renderer.BeginWindow();

    m_renderer.DrawPanel({
        40.0f, 140.0f, 280.0f, 200.0f
        });

    m_renderer.DrawLabel(
        u8"倉庫",
        { 60.0f, 160.0f });

    const char* labels[] = {
        u8"あずける",
        u8"ひきだす"
    };

    for (int i = 0; i < 2; ++i)
    {
        const float y =
            210.0f + 48.0f * static_cast<float>(i);

        if (!m_browsing && i == m_modeIndex)
        {
            m_renderer.DrawCursor({
                60.0f, y + 4.0f, 16.0f, 16.0f
                });
        }

        m_renderer.DrawLabel(
            labels[i],
            { 96.0f, y });
    }

    m_renderer.EndWindow();

    if (m_browsing)
    {
        m_list.Draw(
            m_renderer,
            true,
            m_modeIndex == 0
            ? u8"あずけるアイテム"
            : u8"ひきだすアイテム");
    }

    const auto& session =
        SceneManager::Instance().GetGameSession();

    const auto& bag = session.GetTownInventory();
    const auto& warehouse = session.GetWarehouse();

    m_renderer.BeginWindow();

    m_renderer.DrawLabel(
        std::string(u8"持ち物: ")
        + std::to_string(bag.GetTotalItemCount())
        + " / "
        + std::to_string(bag.GetCapacity()),
        { 380.0f, 470.0f },
        18);

    m_renderer.DrawLabel(
        std::string(u8"倉庫: ")
        + std::to_string(warehouse.GetTotalItemCount())
        + " / "
        + std::to_string(warehouse.GetCapacity()),
        { 650.0f, 470.0f },
        18);

    m_renderer.DrawLabel(
        m_message,
        { 380.0f, 520.0f },
        18);

    m_renderer.DrawLabel(
        u8"上下: 選択  左右: ページ  Enter / A: 決定  Esc / B: 戻る",
        { 40.0f, 610.0f },
        18);

    m_renderer.EndWindow();
}