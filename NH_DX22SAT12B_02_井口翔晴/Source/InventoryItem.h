#pragma once

#include <variant>
#include "Material.h"
#include "ConsumableData.h"
#include "WeaponInstance.h"

using InventoryItem =
std::variant<
	MaterialID, 
	ConsumableID,
	WeaponInstance>;