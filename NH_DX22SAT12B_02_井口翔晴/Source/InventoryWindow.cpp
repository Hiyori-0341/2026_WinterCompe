#include "InventoryWindow.h"
#include "Inventory.h"
#include "MenuRenderer.h"
#include "Material.h"
#include <algorithm>

void InventoryWindow::Open(const Inventory& inventory)
{
	m_rows.clear();
	m_selectedRow = 0;
	m_pageIndex = 0;

	const int materialCount =
		static_cast<int>(MaterialID::Count);

	for (int i = 0; i < materialCount; ++i)
	{
		const auto id = static_cast<MaterialID>(i);
		const int owned = inventory.GetMaterialCount(id);

		for (int n = 0; n < owned; ++n)
		{
			m_rows.push_back({
				InventoryItem{ id },
				GetMaterialInfo(id).name
				});
		}
	}

	const int consumableCount =
		static_cast<int>(ConsumableID::Count);

	for (int i = 0; i < consumableCount; ++i)
	{
		const auto id = static_cast<ConsumableID>(i);
		const auto* data = FindConsumableData(id);

		if (!data)
		{
			continue;
		}

		const int owned = inventory.GetConsumableCount(id);

		for (int n = 0; n < owned; ++n)
		{
			m_rows.push_back({
				InventoryItem{ id },
				data->name
				});
		}
	}
}

void InventoryWindow::Draw(
	MenuRenderer& renderer,
	bool showCursor,
	const char* title) const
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
		title, 
		{ X + 20.0f, Y + 20.0f });

	if (m_rows.empty())
	{
		renderer.DrawLabel(
			u8"持ち物はありません", 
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
			const int row =
				static_cast<int>(i - first);

			const float rowY =
				Y + 64.0f +
				static_cast<float>(row) * ROW_HEIGHT;

			if (row == m_selectedRow && showCursor)
			{
				renderer.DrawCursor({
					X + 20.0f,
					rowY + 4.0f,
					16.0f,
					16.0f
					});
			}

			// カーソルと重ならないよう、文字を右へずらす
			renderer.DrawLabel(
				m_rows[i].name,
				{ X + 52.0f, rowY });
		}
	}

	renderer.DrawLabel(
		std::to_string(m_pageIndex + 1)
		+ " / "
		+ std::to_string(GetPageCount()),
		{ X + WIDTH - 100.0f, Y + 20.0f },
		18);

	renderer.DrawLabel(
		u8"Esc / B：戻る",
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

int InventoryWindow::GetVisibleItemCount() const
{
	const int first =
		m_pageIndex * ITEM_PER_PAGE;

	const int remaining =
		static_cast<int>(m_rows.size()) - first;

	return std::clamp(
		remaining,
		0,
		ITEM_PER_PAGE);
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

	const int lastRow =
		std::max(0, GetVisibleItemCount() - 1);

	m_selectedRow =
		std::min(m_selectedRow, lastRow);
}

void InventoryWindow::Refresh(const Inventory& inventory)
{
	// 更新前の、一覧全体での選択位置
	const int previousIndex =
		m_pageIndex * ITEM_PER_PAGE
		+ m_selectedRow;

	Open(inventory);

	if (m_rows.empty())
	{
		return;
	}

	const int lastIndex =
		static_cast<int>(m_rows.size()) - 1;

	const int selectedIndex =
		std::clamp(previousIndex, 0, lastIndex);

	m_pageIndex =
		selectedIndex / ITEM_PER_PAGE;

	m_selectedRow =
		selectedIndex % ITEM_PER_PAGE;
}

void InventoryWindow::MoveSelection(int direction)
{
	const int count = GetVisibleItemCount();

	if (count == 0 || direction == 0)
	{
		return;
	}

	const int step = direction < 0 ? -1 : 1;

	m_selectedRow =
		(m_selectedRow + step + count) % count;
}

std::optional<InventoryItem>
InventoryWindow::GetSelectedItem() const
{
	if (GetVisibleItemCount() == 0)
	{
		return std::nullopt;
	}

	const std::size_t index =
		static_cast<std::size_t>(m_pageIndex)
		* ITEM_PER_PAGE
		+ m_selectedRow;

	return m_rows[index].item;
}
