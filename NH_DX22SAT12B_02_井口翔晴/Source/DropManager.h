#pragma once
#include <vector>
#include <DirectXMath.h>
#include <optional>
#include "DropItem.h"

class Camera;
class Inventory;

class DropManager
{
    friend class SuspendSystem;
public:
	void Clear();

	// àÀóäí ÇËÇ…ëfçﬁÇóéÇ∆Ç∑
	void Spawn(const std::vector<DropRequest>& requests);

	void Update(float deltaTime, const DirectX::XMFLOAT3& playerPos, float playerRadius, Inventory& inventory);

	void Draw(const Camera& camera) const;

	int GetCount()const;

	bool TryExchangeWeapon(
		const DirectX::XMFLOAT3& playerPos,
		float playerRadius,
		WeaponInstance& equipped);

	std::optional<NearbyWeapon> FindNearbyWeapon(
		const DirectX::XMFLOAT3& playerPos,
		float playerRadius) const;

	bool ExchangeWeapon(
		DropID id,
		const DirectX::XMFLOAT3& playerPos,
		float playerRadius,
		WeaponInstance& equipped);

private:
	std::vector<DropItem> m_items;
	DropID m_nextDropID = 1;

};