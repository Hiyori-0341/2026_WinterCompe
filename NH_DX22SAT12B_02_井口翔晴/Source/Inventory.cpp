#include "Inventory.h"

void Inventory::AddMaterial(MaterialID id, int count)
{
	const auto index = static_cast<std::size_t>(id);

	// ”ÍˆÍŠO‚Ìê‡‚Í‰½‚à‚µ‚È‚¢
	if (index >= m_materials.size() || count <= 0)	return;

	m_materials[static_cast<size_t>(id)] += count;
}

bool Inventory::RemoveMaterial(MaterialID id, int count)
{
    const auto index =
        static_cast<std::size_t>(id);

    if (index >= m_materials.size() || count <= 0)
    {
        return false;
    }

    if (m_materials[index] < count)
    {
        return false;
    }

    m_materials[index] -= count;
    return true;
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
	m_consumables.fill(0);
}

void Inventory::AddConsumable(ConsumableID id, int count)
{
    const auto index = static_cast<std::size_t>(id);

    if (index >= m_consumables.size() || count <= 0)
    {
        return;
    }

    m_consumables[index] += count;
}

bool Inventory::RemoveConsumable(ConsumableID id, int count)
{
    const auto index = static_cast<std::size_t>(id);

    if (index >= m_consumables.size() || count <= 0)
    {
        return false;
    }

    if (m_consumables[index] < count)
    {
        return false;
    }

    m_consumables[index] -= count;
    return true;
}

int Inventory::GetConsumableCount(ConsumableID id) const
{
    const auto index = static_cast<std::size_t>(id);

    if (index >= m_consumables.size())
    {
        return 0;
    }

    return m_consumables[index];
}

int Inventory::GetTotalItemCount() const
{
    int total = 0;

    for (int count : m_materials)
    {
        total += count;
    }

    for (int count : m_consumables)
    {
        total += count;
    }

    return total;
}
