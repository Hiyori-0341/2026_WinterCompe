#include "WeaponData.h"

#include <cstddef>
#include <iterator>

namespace
{
    const WeaponData DATA[] =
    {
        {
            u8"èâä˙èe",
            {
                1.0f,   // damage
                0.15f,  // fireInterval

                12.0f,  // bulletSpeed
                1.5f,   // bulletLifeTime
                0.15f,  // bulletRadius
                
                0.5f,   // muzzleDistance
                0.5f,   // muzzleHeight

				12,     // magazineSize
				1.0f,   // reloadTime
                100
            },
            1,
            0.0f,
            false
        },
        {
            u8"ägéUèe",
            {
                0.8f,
                0.6f,
                10.0f,
                0.8f,
                0.15f,
                0.5f,
                0.5f,
                5,
                1.0f,
                50
            },
            3,
            30.0f,
            true
        },
        {
            u8"òAéÀèe",
            {
                0.5f,
                0.08f,
                14.0f,
                1.0f,
                0.12f,
                0.5f,
                0.5f,
				25,
                2.0f,
                250
            },
            1,
            0.0f,
            true
        },
    };

    static_assert(
        std::size(DATA) ==
        static_cast<std::size_t>(WeaponID::Count));
}

const WeaponData* FindWeaponData(WeaponID id)
{
    const auto index =
        static_cast<std::size_t>(id);

    if (index >= std::size(DATA))
    {
        return nullptr;
    }

    return &DATA[index];
}
