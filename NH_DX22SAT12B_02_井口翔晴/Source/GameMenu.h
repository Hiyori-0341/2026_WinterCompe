#pragma once
#include "MenuType.h"
#include "MenuWindow.h"

class MenuRenderer;

class GameMenu
{
public:
	bool Update(const MenuInput& input);
	void Close();
	bool IsOpen() const;
	MenuPage GetSelectedPage() const;
	void Draw(MenuRenderer& renderer) const;

private:
	MenuWindow m_window;
	bool m_isOpen = false;
};