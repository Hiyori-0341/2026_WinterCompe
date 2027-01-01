#include "MenuRenderer.h"
#include "MenuWindow.h"
#include <iterator>
#include "GameMenu.h"

namespace
{
	struct Entry
	{
		const char* label;
		MenuPage page;
	};

	const Entry ENTRIES[] = 
	{
		{ u8"ステータス・装備", MenuPage::Status },
		{ u8"インベントリ", MenuPage::Inventory },
		{ u8"オプション", MenuPage::Options },
		{ u8"中断して保存", MenuPage::Suspend },
        { u8"終了", MenuPage::Exit },
	};

	constexpr float PANEL_X		=  40.0f;
	constexpr float PANEL_Y		= 140.0f;
	constexpr float PANEL_WIDTH = 280.0f;
	constexpr float FIRST_ROW_Y =  64.0f;
	constexpr float ROW_HEIGHT = 48.0f;
}

void MenuWindow::Reset()
{
	m_selectedIndex = 0;
}

void MenuWindow::MoveSelection(int direction)
{
	const int count = static_cast<int>(std::size(ENTRIES));
	if (count == 0 || direction == 0) return;

	const int step = direction < 0 ? -1 : 1;
	m_selectedIndex = (m_selectedIndex + step + count) % count;
}

MenuPage MenuWindow::GetSelectedPage() const
{
	return ENTRIES[m_selectedIndex].page;
}

int MenuWindow::GetSelectedIndex() const
{
	return m_selectedIndex;
}

void MenuWindow::Draw(MenuRenderer& renderer, bool showCursor) const
{
	const int count = static_cast<int>(std::size(ENTRIES));
	const float footerY = PANEL_Y + FIRST_ROW_Y + count * ROW_HEIGHT + 4.0f;
	const float panelHeight = footerY - PANEL_Y + 40.0f;

	renderer.BeginWindow();
	renderer.DrawPanel({ PANEL_X, PANEL_Y, PANEL_WIDTH, panelHeight });
	renderer.DrawLabel(u8"メニュー", { PANEL_X + 20.0f, PANEL_Y + 16.0f });

	for (int i = 0; i < count; ++i)
	{
		const float y = PANEL_Y + FIRST_ROW_Y + i * ROW_HEIGHT;
		if (i == m_selectedIndex && showCursor)
		{
			renderer.DrawCursor({ PANEL_X + 8.0f, y + 4.0f, 16.0f, 16.0f});
		}

		renderer.DrawLabel(ENTRIES[i].label, { PANEL_X + 56.0f, y });
	}

	renderer.DrawLabel(u8"キャンセル: Esc", { PANEL_X + 20.0f, footerY });
	renderer.EndWindow();
}
