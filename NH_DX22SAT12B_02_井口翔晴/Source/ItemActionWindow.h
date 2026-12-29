#pragma once

class MenuRenderer;

enum class ItemAction
{
	Use,
	Discard,
	Back,
};

class ItemActionWindow
{
public:
	void Open(bool canUse);
	void MoveSelection(int direction);

	ItemAction GetSelectedAction() const;
	void Draw(MenuRenderer& renderer) const;

private:
	int m_selectedIndex = 0;
	bool m_canUse = false;
};