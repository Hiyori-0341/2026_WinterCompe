#pragma once
#include "Material.h"

// 敵の種類。コンペ版は、通常の敵3種類とボス。
enum class EnemyType
{
	Chaser,		// 追跡型: 気づくと追いかけて、体当たりする
	Shooter,	// 遠距離型: 距離を保って、弾を撃つ
	Charger,	// 突進型: 予備動作のあと、まっすぐ突っ込む
	Boss,		// ボス: 体力が減ると、攻撃が変わる
	Count,
};

// 敵の種類ごとの数値。バランスの調整は、このテーブルだけを見ればよい。
struct EnemyData
{
	const char* name;
	float maxHealth;
	float radius;
	float moveSpeed;			// m/秒
	int noticeSteps;			// 気づく距離(プレイヤーまで歩いて何タイルか)
	float contactDamage;		// 接触1回あたりのダメージ
	float attackInterval;		// 接触攻撃の間隔(秒)
	MaterialID dropMaterial;
	float dropRate;				// 0〜1
};

const EnemyData& GetEnemyData(EnemyType type);
