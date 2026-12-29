#pragma once
#include <string>
#include <vector>
#include "Material.h"

class Inventory;
class MenuRenderer;

class InventoryWindow
{
public:
	void Open(const Inventory& inventory);
	void Draw(MenuRenderer& renderer) const;

	void ChangePage(int direction);

private:
	static constexpr int  ITEM_PER_PAGE = 5;

	int m_pageIndex = 0;

	int GetPageCount() const;

private:
	struct Row
	{
		MaterialID material;
		std::string name;
	};

	std::vector<Row> m_rows;


};