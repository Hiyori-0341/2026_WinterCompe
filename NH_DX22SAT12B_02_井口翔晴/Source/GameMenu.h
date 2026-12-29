#pragma once
#include "MenuType.h"
#include "MenuWindow.h"
#include "InventoryWindow.h"

class MenuRenderer;

class GameMenu
{
public:
	bool Update(
		const MenuInput& input,
		const Inventory& inventory);

	void Close();
	bool IsOpen() const;

	MenuPage GetSelectedPage() const;
	void Draw(MenuRenderer& renderer) const;

private:
	MenuWindow m_window;
	InventoryWindow m_inventoryWindow;

	std::vector<MenuPage> m_pages;
};