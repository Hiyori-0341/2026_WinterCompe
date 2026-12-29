#pragma once
#include <memory>

#include "ConsumableData.h"
#include "ConsumableItem.h"

class ConsumableFactory
{
public:
    static std::unique_ptr<ConsumableItem> Create(
        ConsumableID id);
};