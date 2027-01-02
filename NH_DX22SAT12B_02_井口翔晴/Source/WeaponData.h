#pragma once

enum class WeaponID
{
	StarterGun,
	ShotGun,
	RapidGun,
	Count
};

// 武器の性能
struct WeaponStats
{
	float damage = 0.0f;			// ダメージ量
	float fireInterval = 0.0f;		// 発射間隔（秒）

	float bulletSpeed = 0.0f;		// 弾の速度
	float bulletLifeTime = 0.0f;	// 弾の寿命（秒）
	float bulletRadius = 0.0f;		// 弾の半径

	float muzzleDistance = 0.0f;	// 発射位置の距離（プレイヤーからの距離）
	float muzzleHeight = 0.0f;		// 発射位置の高さ（プレイヤーからの高さ）

	int		magazineSize = 0;			// 弾倉の容量
	float	reloadTime = 0.0f;		// リロード時間（秒）
	int		reserveAmmo = 0;			// 予備弾倉
};

// 武器の種類ごとの基本的な情報
struct WeaponData
{
	const char* name = nullptr;		// 武器の名前
	WeaponStats stats;				// 武器の性能

	// 1回の発射で生成する弾数
	int projectileCount = 1;

	// 左端から右端までの広がり角度
	float spreadDegrees = 0.0f;

	// 個体生成時に性能を抽選するか
	bool randomizeStats = false;
};

const WeaponData* FindWeaponData(WeaponID id);