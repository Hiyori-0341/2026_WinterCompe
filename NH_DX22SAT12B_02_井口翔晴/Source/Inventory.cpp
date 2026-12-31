#include "Inventory.h"

Inventory::Inventory(int capacity)
    : m_capacity(capacity > 0 ? capacity : 0)
{
}

bool Inventory::AddMaterial(
    MaterialID id,
    int count)
{
    const auto index =
        static_cast<std::size_t>(id);

    if (index >= m_materials.size() ||
        !CanAdd(count))
    {
        return false;
    }

    m_materials[index] += count;

    return true;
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

bool Inventory::AddConsumable(
    ConsumableID id,
    int count)
{
    const auto index =
        static_cast<std::size_t>(id);

    if (index >= m_consumables.size() ||
        !CanAdd(count))
    {
        return false;
    }

    m_consumables[index] += count;

    return true;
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

void Inventory::RemoveExpiredAfterRun()
{
    for (std::size_t i = 0;
        i < m_consumables.size();
        ++i)
    {
        const auto id =
            static_cast<ConsumableID>(i);

        const auto* data =
            FindConsumableData(id);

        if (data && data->expiresAfterRun)
        {
            m_consumables[i] = 0;
        }
    }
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

int Inventory::GetCapacity() const
{
    return m_capacity;
}

int Inventory::GetFreeSlotCount() const
{
    const int used = GetTotalItemCount();

    if (used >= m_capacity)
    {
        return 0;
    }

    return m_capacity - used;
}

bool Inventory::CanAdd(int count) const
{
    return count > 0 &&
        count <= GetFreeSlotCount();
}

bool Inventory::IsFull() const
{
    return GetFreeSlotCount() == 0;
}