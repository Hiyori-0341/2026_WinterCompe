#include "QuestData.h"

#include <cstddef>
#include <iterator>

namespace
{
    const QuestData DATA[] = {
        {
            u8"’Êí“G‚Ì“¢”°",
            u8"’Êí“G‚ğ5‘Ì“|‚µ‚Ä¶ŠÒ‚·‚é",
            5,
            {
                100, // ‚¨‹à

                {
                    { MaterialID::Jelly, 3 },
                    { MaterialID::MagicShard, 1 },
                }
            }
        },
    };

    static_assert(
        std::size(DATA) ==
        static_cast<std::size_t>(QuestID::Count));
}

const QuestData* FindQuestData(QuestID id)
{
    const auto index =
        static_cast<std::size_t>(id);

    if (index >= std::size(DATA))
    {
        return nullptr;
    }

    return &DATA[index];
}