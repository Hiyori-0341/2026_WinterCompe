#include "Inventory.h"

void Inventory::AddMaterial(MaterialID id, int count)
{
	const auto index = static_cast<std::size_t>(id);

	// ”ÍˆÍŠO‚Ìê‡‚Í‰½‚à‚µ‚È‚¢
	if (index >= m_materials.size() || count <= 0)	return;

	m_materials[static_cast<size_t>(id)] += count;
}

int Inventory::GetMaterialCount(MaterialID id) const
{
	const auto index = static_cast<std::size_t>(id);

	// ‘fÞ‚ÌID‚ð•Ô‚·
	if (index >= m_materials.size()) return 0;

	return m_materials[index];

}

void Inventory::Clear()
{
	m_materials.fill(0);
}