#include <iterator>
#include "ConsumableData.h"

namespace
{
    const ConsumableData DATA[] =
    {
        { u8"‰ñ•œ–ò", 30.0f },
		{ u8"‰ž‹}‰ñ•œ–ò", 30.0f, true },
	};

    static_assert(
        std::size(DATA) ==
        static_cast<std::size_t>(ConsumableID::Count));
}

const ConsumableData* FindConsumableData(ConsumableID id)
{
    const auto index = static_cast<std::size_t>(id);

    if (index >= std::size(DATA))
    {
        return nullptr;
    }

    return &DATA[index];
}
