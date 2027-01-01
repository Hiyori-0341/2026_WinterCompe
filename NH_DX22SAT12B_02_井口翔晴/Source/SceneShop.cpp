#include "SceneShop.h"
#include <algorithm>
#include "InputManager.h"
#include "SceneManager.h"

namespace
{
    const char* UnlockMessage(BuildUnlockResult result)
    {
        switch (result)
        {
        case BuildUnlockResult::Success: return u8"解放しました。開始ビルド選択から選べます。";
        case BuildUnlockResult::NotEnoughMoney: return u8"お金が足りません。";
        case BuildUnlockResult::NotEnoughMaterials: return u8"倉庫の素材が足りません。";
        case BuildUnlockResult::AlreadyUnlocked: return u8"既に解放済みです。";
        case BuildUnlockResult::Busy: return u8"現在は解放できません。";
        case BuildUnlockResult::InvalidBuild: return u8"ビルドが見つかりません。";
        case BuildUnlockResult::InvalidCost: return u8"解放条件のデータに問題があります。";
        }
        return u8"解放できませんでした。";
    }
}

SceneShop::SceneShop()
{
    if (!m_renderer.Init())
        MessageBoxA(nullptr, "Failed to initialize shop.", "Error", MB_OK);
    RefreshBuilds();
}

void SceneShop::RefreshBuilds()
{
    m_buildIDs.clear();
    const auto& session = SceneManager::Instance().GetGameSession();
    for (int i = 0; i < static_cast<int>(BuildID::Count); ++i)
    {
        const auto id = static_cast<BuildID>(i);
        if (FindBuildData(id) && !session.IsBuildUnlocked(id)) m_buildIDs.push_back(id);
    }
    m_selectedIndex = m_buildIDs.empty() ? 0
        : std::clamp(m_selectedIndex, 0, static_cast<int>(m_buildIDs.size()) - 1);
}

void SceneShop::Update()
{
    auto& input = InputManager::Instance();
    auto& manager = SceneManager::Instance();
    if (input.IsTrigger(InputAction::Cancel))
    {
        if (m_page == Page::Main) manager.RequestChange(SceneType::Town);
        else m_page = m_page == Page::Confirm ? Page::Builds : Page::Main;
        m_message.clear();
        return;
    }
    if (!m_renderer.IsReady()) return;
    if (input.IsTrigger(InputAction::Decide))
    {
        if (m_page == Page::Main)
        {
            RefreshBuilds();
            m_page = Page::Builds;
            m_message.clear();
        }
        else if (m_page == Page::Builds && !m_buildIDs.empty())
        {
            m_page = Page::Confirm;
            m_confirmYes = false;
            m_message.clear();
        }
        else if (m_page == Page::Confirm)
        {
            if (m_confirmYes && !m_buildIDs.empty())
            {
                const auto result = manager.UnlockBuild(m_buildIDs[m_selectedIndex]);
                m_message = UnlockMessage(result);
                RefreshBuilds();
            }
            m_page = Page::Builds;
        }
        return;
    }
    const bool up = input.IsRepeat(InputAction::Up);
    const bool down = input.IsRepeat(InputAction::Down);
    if (m_page == Page::Confirm)
    {
        const bool left = input.IsRepeat(InputAction::Left);
        const bool right = input.IsRepeat(InputAction::Right);
        if ((up != down) || (left != right)) m_confirmYes = !m_confirmYes;
    }
    else if (m_page == Page::Builds && !m_buildIDs.empty() && up != down)
    {
        const int count = static_cast<int>(m_buildIDs.size());
        m_selectedIndex = (m_selectedIndex + (up ? -1 : 1) + count) % count;
        m_message.clear();
    }
}

void SceneShop::Draw()
{
    if (!m_renderer.IsReady()) return;
    const auto& session = SceneManager::Instance().GetGameSession();
    m_renderer.BeginWindow();
    m_renderer.DrawPanel({ 40, 30, 1200, 70 });
    m_renderer.DrawPanel({ 40, 110, 440, 440 });
    m_renderer.DrawPanel({ 500, 110, 740, 440 });
    m_renderer.DrawPanel({ 40, 570, 1200, 110 });
    m_renderer.DrawLabel(u8"ショップ", { 65, 50 }, 26);
    m_renderer.DrawLabel(std::string(u8"所持金: ") + std::to_string(session.GetMoney()) + " G", { 850, 55 }, 20);
    if (m_page == Page::Main)
    {
        // 今後の消耗品購入などは、このショップメニューへ追加する。
        m_renderer.DrawCursor({ 60, 180, 16, 16 });
        m_renderer.DrawLabel(u8"ビルド解放", { 90, 175 }, 24);
        m_renderer.DrawLabel(u8"お金・倉庫の素材で開始ビルドを解放します。", { 525, 175 }, 20);
    }
    else if (m_buildIDs.empty())
    {
        m_renderer.DrawLabel(u8"全ビルド解放済みです。", { 65, 175 }, 22);
    }
    else
    {
        constexpr int PER_PAGE = 5;
        const int count = static_cast<int>(m_buildIDs.size());
        const int first = m_selectedIndex / PER_PAGE * PER_PAGE;
        const int last = (std::min)(first + PER_PAGE, count);
        m_renderer.DrawLabel(std::to_string(first / PER_PAGE + 1) + " / "
            + std::to_string((count + PER_PAGE - 1) / PER_PAGE), { 380, 125 }, 18);
        for (int i = first; i < last; ++i)
        {
            const float y = 175.0f + (i - first) * 60.0f;
            if (i == m_selectedIndex) m_renderer.DrawCursor({ 60, y + 4, 16, 16 });
            m_renderer.DrawLabel(FindBuildData(m_buildIDs[i])->name, { 90, y }, 24);
        }
        const auto* data = FindBuildData(m_buildIDs[m_selectedIndex]);
        m_renderer.DrawLabel(data->name, { 525, 145 }, 26);
        m_renderer.DrawLabel(data->description, { 525, 190 }, 20);
        m_renderer.DrawLabel(std::string(u8"必要金額: ") + std::to_string(data->unlock.money) + " G", { 525, 235 }, 22);
        m_renderer.DrawLabel(u8"必要素材（倉庫から消費）", { 525, 280 }, 20);
        float y = 320;
        if (data->unlock.materials.empty()) m_renderer.DrawLabel(u8"なし", { 550, y }, 20);
        for (const auto& material : data->unlock.materials)
        {
            m_renderer.DrawLabel(std::string(GetMaterialInfo(material.id).name) + ": "
                + std::to_string(session.GetWarehouse().GetMaterialCount(material.id))
                + " / " + std::to_string(material.count), { 550, y }, 20);
            y += 30;
        }
        if (m_page == Page::Confirm)
        {
            m_renderer.DrawLabel(u8"この条件で解放しますか？", { 525, 460 }, 22);
            m_renderer.DrawCursor({ m_confirmYes ? 525.0f : 735.0f, 505, 16, 16 });
            m_renderer.DrawLabel(u8"はい", { 550, 500 }, 22);
            m_renderer.DrawLabel(u8"いいえ", { 760, 500 }, 22);
        }
    }
    m_renderer.DrawLabel(m_message, { 65, 590 }, 18);
    m_renderer.DrawLabel(u8"上下: 選択    Enter / A: 決定    Esc / B: 戻る", { 65, 640 }, 18);
    m_renderer.EndWindow();
}
