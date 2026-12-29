#pragma once
#include "MenuType.h"

class MenuRenderer;

class MenuWindow
{
public:
	void Reset();
	void MoveSelection(int direction);
	MenuPage GetSelectedPage() const;
	int GetSelectedIndex() const;
	void Draw(MenuRenderer& renderer, bool showCursor = true) const;

private:
	int m_selectedIndex = 0;

};