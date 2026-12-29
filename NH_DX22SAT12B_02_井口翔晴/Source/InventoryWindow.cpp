#include "InventoryWindow.h"
#include "Inventory.h"
#include "MenuRenderer.h"
#include "Material.h"
#include <algorithm>

void InventoryWindow::Open(const Inventory& inventory)
{
	m_rows.clear();
	m_pageIndex = 0;

	const int count =
		static_cast<int>(MaterialID::Count);

	for (int i = 0; i < count; ++i)
	{
		const auto id = static_cast<MaterialID>(i);
		const int owned = inventory.GetMaterialCount(id);

		for (int n = 0; n < owned; ++n)
		{
			m_rows.push_back({
				id,
				GetMaterialInfo(id).name
				});
		}
	}
}

void InventoryWindow::Draw(MenuRenderer& renderer) const
{
	constexpr float X = 360.0f;
	constexpr float Y = 140.0f;
	constexpr float WIDTH = 500.0f;
	constexpr float HEIGHT = 300.0f;
	constexpr float ROW_HEIGHT = 40.0f;

	renderer.BeginWindow();

	renderer.DrawPanel({
	X, Y, WIDTH, HEIGHT
		});

	renderer.DrawLabel(
		u8"éùÇøï®", 
		{ X + 20.0f, Y + 20.0f });

	if (m_rows.empty())
	{
		renderer.DrawLabel(
			u8"éùÇøï®ÇÕÇ†ÇËÇ‹ÇπÇÒ", 
			{ X + 20.0f, Y + 64.0f });
	}
	else
	{
		const std::size_t first =
			static_cast<std::size_t>(m_pageIndex)
			* ITEM_PER_PAGE;

		const std::size_t last = std::min(
			first + ITEM_PER_PAGE,
			m_rows.size());

		for (std::size_t i = first; i < last; ++i)
		{
			const float rowY =
				Y + 64.0f +
				static_cast<float>(i - first)
				* ROW_HEIGHT;

			renderer.DrawLabel(
				m_rows[i].name,
				{ X + 20.0f, rowY });
		}
	}

	renderer.DrawLabel(
		std::to_string(m_pageIndex + 1)
		+ " / "
		+ std::to_string(GetPageCount()),
		{ X + WIDTH - 100.0f, Y + 20.0f },
		18);

	renderer.DrawLabel(
		u8"Esc / BÅFñﬂÇÈ",
		{ X + 20.0f, Y + HEIGHT - 40.0f },
		18);

	renderer.EndWindow();
}

int InventoryWindow::GetPageCount() const
{
	const int itemCount =
		static_cast<int>(m_rows.size());

	return std::max(
		1,
		(itemCount + ITEM_PER_PAGE - 1)
		/ ITEM_PER_PAGE);
}

void InventoryWindow::ChangePage(int direction)
{
	if (direction < 0 && m_pageIndex > 0)
	{
		--m_pageIndex;
	}
	else if (
		direction > 0 &&
		m_pageIndex + 1 < GetPageCount())
	{
		++m_pageIndex;
	}
}