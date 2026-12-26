#pragma once
#include "BossEnemy.h"

// ƒ{ƒXƒXƒ‰ƒCƒ€‚ÌîóUŒ‚‚Ìƒf[ƒ^
struct SlimeFanAttackData
{
	BossActionTiming timing;
	int count;				 // ”­Ë‚·‚é’e‚Ì”
	float stepAngleDegrees;  // ’e‚ÌŠÔŠuŠp“x
	float speed;			 // ’e‚Ì‘¬“x
	float lifeTime;			 // ’e‚Ìõ–½
	float radius;			 // ’e‚Ì”¼Œa
	float damage;			 // ’e‚Ìƒ_ƒ[ƒW
};

struct BossSlimeData
{
	float firstWaitSeconds; // ‰‰ñ‚Ì‘Ò‹@ŠÔ
	float poweredHealthRatio; // ‹­‰»ó‘Ô‚É‚È‚é‘Ì—ÍŠ„‡
	SlimeFanAttackData normalAttack; // ’ÊíUŒ‚
	SlimeFanAttackData poweredAttack; // ‹­‰»UŒ‚
};

const BossSlimeData& GetBossSlimeData();