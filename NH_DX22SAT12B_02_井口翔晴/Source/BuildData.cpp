#include "BuildData.h"

#include <cstddef>
#include <iterator>

namespace
{
    const BuildData DATA[] = {
        {
            u8"•W€",
            u8"‰ñ•œ–ò‚ª‘½‚¢AˆÀ’è‚µ‚½\¬",
            WeaponID::StarterGun,
            2,
            { true, 0, {} }
        },
        {
            u8"ŠgU",
            u8"‹ß‹——£‚Å•¡”‚Ì’e‚ğ“–‚Ä‚é\¬",
            WeaponID::ShotGun,
            1,
            { false, 300, {} }
        },
        {
            u8"˜AË",
            u8"‘f‘‚¢˜AË‚ÅUŒ‚‚·‚é\¬",
            WeaponID::RapidGun,
            1,
            { false, 500, { { MaterialID::Jelly, 5 }, { MaterialID::MagicShard, 3 } } }
        },
    };

    static_assert(
        std::size(DATA) ==
        static_cast<std::size_t>(BuildID::Count));
}

const BuildData* FindBuildData(BuildID id)
{
    const auto index =
        static_cast<std::size_t>(id);

    if (index >= std::size(DATA))
    {
        return nullptr;
    }

    return &DATA[index];
}

std::optional<RunStartConfig> MakeRunStartConfig(
    BuildID id,
    unsigned int seed)
{
    const auto* data = FindBuildData(id);

    if (!data)
    {
        return std::nullopt;
    }

    RunStartConfig config{};

    config.initialWeapon = data->initialWeapon;
    config.initialEmergencyPotionCount =
        data->emergencyPotionCount;
    config.baseSeed = seed;

    return config;
}