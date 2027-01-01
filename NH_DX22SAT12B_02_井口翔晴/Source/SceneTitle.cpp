#include "SceneTitle.h"
#include "SceneManager.h"
#include "SaveSystem.h"
#include "InputManager.h"
#include "Defines.h"
#include <cmath>

SceneTitle::SceneTitle()
{
    m_hasSave = SaveSystem::Exists();
    if (!m_renderer.Init()) MessageBoxA(nullptr, "Title initialization failed.", "Error", MB_OK);
}
void SceneTitle::Update()
{
    auto& input = InputManager::Instance();
    auto& manager = SceneManager::Instance();
    m_elapsed += 1.0f / fFPS;
    if (!m_renderer.IsReady()) return;
    if (m_stage == Stage::Prompt)
    {
        bool pressed = false;
        for (int key = 1; key < 256; ++key) pressed |= input.IsKeyTrigger(static_cast<BYTE>(key));
        auto& controller = input.GetController();
        for (unsigned int bit = 1; bit <= 0x8000; bit <<= 1)
            pressed |= controller.IsButtonTrigger(static_cast<WORD>(bit));
        pressed |= controller.GetLeftTrigger() > 0.5f || controller.GetRightTrigger() > 0.5f;
        if (pressed) m_stage = Stage::Menu;
        return;
    }
    if (m_stage == Stage::ConfirmNew)
    {
        if (input.IsTrigger(InputAction::Cancel)) { m_stage = Stage::Menu; return; }
        if (input.IsTrigger(InputAction::Decide))
        {
            if (m_confirmYes) manager.NewGame();
            else m_stage = Stage::Menu;
            return;
        }
        if (input.IsRepeat(InputAction::Up) != input.IsRepeat(InputAction::Down)) m_confirmYes = !m_confirmYes;
        return;
    }
    if (input.IsTrigger(InputAction::Cancel)) { m_stage = Stage::Prompt; return; }
    const int count = m_hasSave ? 3 : 2;
    if (input.IsTrigger(InputAction::Decide))
    {
        if (m_hasSave && m_selectedIndex == 0) manager.ContinueGame();
        else if (m_selectedIndex == count - 1) PostQuitMessage(0);
        else if (m_hasSave) { m_confirmYes = false; m_stage = Stage::ConfirmNew; }
        else manager.NewGame();
        return;
    }
    const bool up = input.IsRepeat(InputAction::Up), down = input.IsRepeat(InputAction::Down);
    if (up != down) m_selectedIndex = (m_selectedIndex + (up ? -1 : 1) + count) % count;
}
void SceneTitle::Draw()
{
    if (!m_renderer.IsReady()) return;
    m_renderer.BeginWindow();
    m_renderer.DrawPanel({ 180, 100, 920, 500 });
    m_renderer.DrawLabel(u8"タイトル", { 540, 145 }, 32);
    if (m_stage == Stage::Prompt)
    {
        if (std::sin(m_elapsed * 3.0f) > -0.5f)
            m_renderer.DrawLabel("Press Any Button", { 490, 330 }, 28);
    }
    else if (m_stage == Stage::ConfirmNew)
    {
        m_renderer.DrawLabel(u8"セーブデータを上書きして、はじめから遊びますか？", { 280, 260 }, 24);
        m_renderer.DrawLabel(u8"現在の地上データは失われます。", { 280, 305 }, 20);
        m_renderer.DrawLabel(u8"はい", { 500, 390 }, 24);
        m_renderer.DrawLabel(u8"いいえ", { 500, 450 }, 24);
        m_renderer.DrawCursor({ 460, m_confirmYes ? 394.0f : 454.0f, 16, 16 });
    }
    else
    {
        const char* entries[] = { u8"続きから", u8"はじめから", u8"ゲームをやめる" };
        const int first = m_hasSave ? 0 : 1;
        for (int i = first; i < 3; ++i)
        {
            const float y = 280.0f + (i - first) * 70.0f;
            m_renderer.DrawLabel(entries[i], { 480, y }, 26);
            if (i - first == m_selectedIndex) m_renderer.DrawCursor({ 440, y + 4, 16, 16 });
        }
        m_renderer.DrawLabel(u8"上下: 選択    Enter / A: 決定", { 400, 545 }, 20);
    }
    m_renderer.EndWindow();
}
