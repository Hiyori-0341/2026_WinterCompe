#include "GameMenu.h"
#include "MenuRenderer.h"

bool GameMenu::Update(const MenuInput& input, const Inventory& inventory)
{
	if (!IsOpen())
	{
		if (!input.toggle)
			return false;

		m_window.Reset();
		m_pages.push_back(MenuPage::Main);

		// 開いたフレームは他の操作を受け付けない
		return true;
	}

	// メニュー全体を閉じる
	if (input.toggle)
	{
		Close();
		return true;
	}

	// キャンセルでは１つ前のページに戻る
	if (input.cancel)
	{
		if (m_pages.size() > 1)
		{
			m_pages.pop_back();
		}
		else
		{
			Close();
		}

		return true;
	}

	const MenuPage current = m_pages.back();

	if (current == MenuPage::Main)
	{
		if (input.decide)
		{
			const MenuPage selected = 
				m_window.GetSelectedPage();

			if (selected == MenuPage::Inventory)
			{
				m_inventoryWindow.Open(inventory);
				m_pages.push_back(MenuPage::Inventory);
			}

			// 遷移先で同じ決定入力を処理しない
			return true;
		}

		if (input.up != input.down)
		{
			m_window.MoveSelection(
				input.up ? -1 : 1);
		}
	}
	else if (current == MenuPage::Inventory)
	{
		if (input.left != input.right)
		{
			m_inventoryWindow.ChangePage(
				input.left ? -1 : 1);
		}
	}

	// 持ち物画面は表示と戻る操作のみ
	return true;
}

void GameMenu::Close()
{
	m_pages.clear();
}

bool GameMenu::IsOpen() const
{
	return !m_pages.empty();
}

void GameMenu::Draw(MenuRenderer& renderer) const
{
	if (!IsOpen() || !renderer.IsReady()) return;

	// 左側にメインメニューを残す
	m_window.Draw(renderer);

	// 選択したウィンドウを後から描画する
	if (m_pages.back() == MenuPage::Inventory)
	{
		m_inventoryWindow.Draw(renderer);
	}
}
 
MenuPage GameMenu::GetSelectedPage() const
{
	return m_window.GetSelectedPage();
}