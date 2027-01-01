#pragma once
#include <optional>
#include "MenuType.h"
#include "MenuWindow.h"
#include "InventoryWindow.h"
#include "ItemActionWindow.h"
#include "WeaponStatusWindow.h"

class MenuRenderer;

struct ItemActionRequest
{
	ItemAction action;
	InventoryItem item;
};

class GameMenu
{
public:
	bool Update(
		const MenuInput& input,
		const Inventory& inventory,
		const WeaponInstance& equipped,
		const StatusDisplayInfo& statusInfo);

    bool ConsumeSuspendRequest();
	void Close();
	bool IsOpen() const;

	MenuPage GetSelectedPage() const;
	void Draw(MenuRenderer& renderer) const;

	std::optional<ItemActionRequest> ConsumeItemAction();

	void FinishItemAction(const Inventory& inventory);

private:
    bool m_suspendYes = false;
    bool m_pendingSuspend = false;
	MenuWindow m_window;
	InventoryWindow m_inventoryWindow;
	ItemActionWindow m_actionWindow;
	WeaponStatusWindow m_statusWindow;

	std::optional<InventoryItem> m_actionTarget;
	std::optional<ItemActionRequest> m_pendingItemAction;
	std::vector<MenuPage> m_pages;
};