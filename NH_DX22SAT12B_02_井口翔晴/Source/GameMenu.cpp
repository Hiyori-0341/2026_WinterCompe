#include "GameMenu.h"
#include "MenuRenderer.h"
#include "ConsumableFactory.h"

bool GameMenu::Update(
	const MenuInput& input,
	const Inventory& inventory,
	const WeaponInstance& equipped,
	const StatusDisplayInfo& statusInfo)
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
		if (m_pages.back() == MenuPage::ItemAction)
		{
			m_actionTarget.reset();
			m_pendingItemAction.reset();
		}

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

			if (selected == MenuPage::Status)
			{
				m_statusWindow.OpenEquipment(
					equipped,
					statusInfo);

				m_pages.push_back(MenuPage::Status);
			}
			else if (selected == MenuPage::Inventory)
			{
				m_inventoryWindow.Open(inventory);
				m_pages.push_back(MenuPage::Inventory);
			}
            else if (selected == MenuPage::Suspend)
            {
                m_suspendYes = false;
                m_pages.push_back(MenuPage::Suspend);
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
    else if (current == MenuPage::Suspend)
    {
        if (input.decide)
        {
            if (m_suspendYes) m_pendingSuspend = true;
            else m_pages.pop_back();
            return true;
        }
        if (input.up != input.down) m_suspendYes = !m_suspendYes;
    }
	else if (current == MenuPage::Inventory)
	{
		if (input.decide)
		{
			const auto selected =
				m_inventoryWindow.GetSelectedItem();

			if (selected)
			{
				m_actionTarget = selected;

				const bool canUse =
					std::holds_alternative<ConsumableID>(*selected);

				m_actionWindow.Open(canUse);
				m_pages.push_back(MenuPage::ItemAction);
			}

			return true;
		}

		if (input.left != input.right)
		{
			m_inventoryWindow.ChangePage(
				input.left ? -1 : 1);

			// 同じフレームに上下移動も実行しない
			return true;
		}

		if (input.up != input.down)
		{
			m_inventoryWindow.MoveSelection(
				input.up ? -1 : 1);
		}
	}
	else if (current == MenuPage::ItemAction)
	{
		if (input.decide)
		{
			const ItemAction action =
				m_actionWindow.GetSelectedAction();

			if (action == ItemAction::Back)
			{
				m_pages.pop_back();
				m_actionTarget.reset();
			}
			else if (
				m_actionTarget &&
				(action == ItemAction::Use ||
					action == ItemAction::Discard))
			{
				m_pendingItemAction = ItemActionRequest{
					action,
					*m_actionTarget
				};
			}

			return true;
		}

		if (input.up != input.down)
		{
			m_actionWindow.MoveSelection(
				input.up ? -1 : 1);
		}
	}

	// 持ち物画面は表示と戻る操作のみ
	return true;
}

void GameMenu::Close()
{
    m_pendingSuspend = false;
    m_suspendYes = false;
	m_statusWindow.Close();
	m_pages.clear();
	m_actionTarget.reset();
	m_pendingItemAction.reset();
}

bool GameMenu::IsOpen() const
{
	return !m_pages.empty();
}

void GameMenu::Draw(MenuRenderer& renderer) const
{
	if (!IsOpen() || !renderer.IsReady()) return;

	const MenuPage current = m_pages.back();


	// 左側にメインメニューを残す
	m_window.Draw(
		renderer, 
		m_pages.back() == MenuPage::Main);

	// 選択したウィンドウを後から描画する
	if (current == MenuPage::Inventory ||
		current == MenuPage::ItemAction)
	{
		m_inventoryWindow.Draw(
			renderer,
			current == MenuPage::Inventory);
	}

	if (current == MenuPage::ItemAction)
	{
		m_actionWindow.Draw(renderer);
	}

	if (current == MenuPage::Status)
	{
		m_statusWindow.Draw(renderer);
	}
    if (current == MenuPage::Suspend)
    {
        renderer.BeginWindow();
        renderer.DrawPanel({350,180,850,340});
        renderer.DrawLabel(u8"探索を保存してタイトルへ戻りますか？", {380,220},24);
        renderer.DrawLabel(u8"再開が成功すると中断データは消費されます。", {380,270},20);
        renderer.DrawLabel(u8"はい", {430,350},24);
        renderer.DrawLabel(u8"いいえ", {430,410},24);
        renderer.DrawCursor({390,m_suspendYes?354.0f:414.0f,16,16});
        renderer.EndWindow();
    }
}
 
MenuPage GameMenu::GetSelectedPage() const
{
	return m_window.GetSelectedPage();
}

std::optional<ItemActionRequest>
GameMenu::ConsumeItemAction()
{
	auto request = m_pendingItemAction;
	m_pendingItemAction.reset();

	return request;
}

void GameMenu::FinishItemAction(const Inventory& inventory)
{
	m_pendingItemAction.reset();
	m_actionTarget.reset();

	if (!IsOpen() ||
		m_pages.back() != MenuPage::ItemAction)
	{
		return;
	}

	m_pages.pop_back();
	m_inventoryWindow.Refresh(inventory);
}
bool GameMenu::ConsumeSuspendRequest()
{
    const bool requested=m_pendingSuspend;
    m_pendingSuspend=false;
    return requested;
}