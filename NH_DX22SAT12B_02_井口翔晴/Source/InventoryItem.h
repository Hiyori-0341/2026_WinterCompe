#pragma once

#include <variant>
#include "Material.h"
#include "ConsumableData.h"

using InventoryItem =
std::variant<MaterialID, ConsumableID>;