#pragma once
#include <array>
#include "Material.h"
#include "ConsumableData.h"

// ‚¿•¨	@Á–Õ•i‚â‘•”õ‚ğ‚±‚±‚É’Ç‰Á‚µ‚Ä‚¢‚­
// ’Tõ’†ŠK‘w‚ğŒ×‚¢‚Å‚¿‰z‚·‚Ì‚ÅARunState‚É‚½‚¹‚é
class Inventory
{
public:
	Inventory() = default;
	explicit Inventory(int capacity);

	bool AddMaterial(MaterialID id, int count = 1);
	bool RemoveMaterial(MaterialID id, int count = 1);
	int GetMaterialCount(MaterialID id)const;

	// ‹ó‚É‚·‚é
	void Clear();

private:
	std::array<int, static_cast<size_t>(MaterialID::Count)> m_materials{};

public:
	bool AddConsumable(ConsumableID id, int count = 1);
	bool RemoveConsumable(ConsumableID id, int count = 1);
	void RemoveExpiredAfterRun();
	int GetConsumableCount(ConsumableID id) const;
	int GetTotalItemCount() const;

private:
	std::array<int,
		static_cast<std::size_t>(ConsumableID::Count)> m_consumables{};

private:
	static constexpr int DEFAULT_CAPACITY = 20;

	int m_capacity = DEFAULT_CAPACITY;
public:
	int GetCapacity() const;
	int GetFreeSlotCount() const;

	bool CanAdd(int count = 1) const;
	bool IsFull() const;

};
