#pragma once
#include <string>
#include <vector>
#include <optional>
#include "Material.h"
#include "InventoryItem.h"

class Inventory;
class MenuRenderer;

class InventoryWindow
{
public:
	void Open(const Inventory& inventory);
	void Draw(
		MenuRenderer& renderer,
		bool showCursor = true,
		const char* title = u8"éùÇøï®") const;

	void ChangePage(int direction);
	void Refresh(const Inventory& inventory);

public:
	void MoveSelection(int direction);

public:
	std::optional<InventoryItem> GetSelectedItem() const;

private:
	static constexpr int  ITEM_PER_PAGE = 5;

	int m_pageIndex = 0;
	int m_selectedRow = 0;

	int GetPageCount() const;
	int GetVisibleItemCount() const;

private:
	struct Row
	{
		InventoryItem item;
		std::string name;
	};

	std::vector<Row> m_rows;


};