#include "BossSlimeData.h"

const BossSlimeData& GetBossSlimeData()
{
    static const BossSlimeData data = 
    {
        2.0f, // ‰‰ñ‚Ì‘Ò‹@ŠÔ
        0.5f, // ‹­‰»ó‘Ô‚É‚È‚é‘Ì—ÍŠ„‡
        { 
            { 0.8f, 0.2f, 1.5f },
            3, 12.0f, 6.0f, 4.0f, 0.15f , 3.0f
        }, // ’ÊíUŒ‚

        { 
            { 0.6f, 0.2f, 1.2f },
            5, 12.0f, 6.0f, 4.0f, 0.15f , 6.0f
        } // ‹­‰»UŒ‚
	};

	return data;
}
