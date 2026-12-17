#pragma once
#include <array>
#include "Material.h"

// ‚¿•¨	@Á–Õ•i‚â‘•”õ‚ğ‚±‚±‚É’Ç‰Á‚µ‚Ä‚¢‚­
// ’Tõ’†ŠK‘w‚ğŒ×‚¢‚Å‚¿‰z‚·‚Ì‚ÅARunState‚É‚½‚¹‚é
class Inventory
{
public:
	void AddMaterial(MaterialID id, int count = 1);
	int GetMaterialCount(MaterialID id)const;

	// ‹ó‚É‚·‚é
	void Clear();

private:
	std::array<int, static_cast<size_t>(MaterialID::Count)> m_materials{};
};
