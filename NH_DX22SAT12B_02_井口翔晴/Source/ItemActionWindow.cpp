#include "ItemActionWindow.h"
#include "MenuRenderer.h"

void ItemActionWindow::Open(bool canUse)
{
	m_canUse = canUse;

	// 使えない品物では捨てるから選択する
	m_selectedIndex = m_canUse ? 0 : 1;
}

void ItemActionWindow::MoveSelection(int direction)
{
    if (direction == 0) return;

    const int step = direction < 0 ? -1 : 1;

    do
    {
        m_selectedIndex =
            (m_selectedIndex + step + 3) % 3;
    } while (!m_canUse && m_selectedIndex == 0);
}
ItemAction ItemActionWindow::GetSelectedAction() const
{
    switch (m_selectedIndex)
    {
    case 0:
        return ItemAction::Use;

    case 1:
        return ItemAction::Discard;

    default:
        return ItemAction::Back;
    }
}

void ItemActionWindow::Draw(MenuRenderer& renderer) const
{
    constexpr float X = 880.0f;
    constexpr float Y = 180.0f;
    constexpr float WIDTH = 300.0f;
    constexpr float HEIGHT = 220.0f;

    const char* labels[] = {
        m_canUse ? u8"使う" : u8"使う（未対応）",
        u8"捨てる",
        u8"戻る"
    };

    renderer.BeginWindow();

    renderer.DrawPanel({
        X, Y, WIDTH, HEIGHT
        });

    renderer.DrawLabel(
        u8"操作",
        { X + 20.0f, Y + 16.0f });

    for (int i = 0; i < 3; ++i)
    {
        const float rowY = Y + 64.0f + i * 40.0f;

        if (i == m_selectedIndex)
        {
            renderer.DrawCursor({
                X + 20.0f,
                rowY + 4.0f,
                16.0f,
                16.0f
                });
        }

        renderer.DrawLabel(
            labels[i],
            { X + 52.0f, rowY });
    }

    renderer.EndWindow();
}