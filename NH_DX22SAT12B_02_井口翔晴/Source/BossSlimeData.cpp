#include "BossSlimeData.h"

const BossSlimeData& GetBossSlimeData()
{
    static const BossSlimeData data = 
    {
        2.0f, // ‰‰ñ‚Ì‘Ò‹@ŠÔ
        0.5f, // ‹­‰»ó‘Ô‚É‚È‚é‘Ì—ÍŠ„‡
        // ’Êí
        {
            // ’Êí
            { 0.8f, 1.0f, 1.5f },
            12, 30.0f, 6.0f, 4.0f, 0.15f, 3.0f
        },

        // ‘Ì—Í”¼•ªˆÈ‰º
        {
            // ‹­‰»
            { 0.6f, 1.2f, 1.2f },
            18, 20.0f, 6.0f, 4.0f, 0.15f, 6.0f
        }
	};

	return data;
}
