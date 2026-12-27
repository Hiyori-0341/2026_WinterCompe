#include "GameMenu.h"
#include "MenuRenderer.h"

bool GameMenu::Update(const MenuInput& input)
{
	if (!m_isOpen)
	{
		if (!input.toggle) return false;
		m_isOpen = true;
		m_window.Reset();
		return true;
	}

	if (input.toggle || input.cancel)
	{
		Close();
		return true;
	}

	if (input.up != input.down)
		m_window.MoveSelection(input.up ? -1 : 1);

	return true;
}

void GameMenu::Close()
{
	m_isOpen = false;
}

bool GameMenu::IsOpen() const
{
	return m_isOpen;
}

void GameMenu::Draw(MenuRenderer& renderer) const
{
	if (!m_isOpen || !renderer.IsReady()) return;
	m_window.Draw(renderer);
}
 
MenuPage GameMenu::GetSelectedPage() const
{
	return m_window.GetSelectedPage();
}