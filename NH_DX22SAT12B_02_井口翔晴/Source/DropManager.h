#pragma once
#include <vector>
#include <DirectXMath.h>
#include "DropItem.h"

class Camera;
class Inventory;

class DropManager
{
public:
	void Clear();

	// ˆË—Š’Ê‚è‚É‘fŞ‚ğ—‚Æ‚·
	void Spawn(const std::vector<DropRequest>& requests);

	void Update(float deltaTime, const DirectX::XMFLOAT3& playerPos, float playerRadius, Inventory& inventory);

	void Draw(const Camera& camera) const;

	int GetCount()const;

private:
	std::vector<DropItem> m_items;

};