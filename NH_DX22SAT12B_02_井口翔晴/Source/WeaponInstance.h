#pragma once

#include <random>
#include <vector>

#include "WeaponData.h"
#include "ShotRequest.h"

class WeaponInstance
{
    friend class SuspendSystem;
public:
    // 基準値そのままで生成する
    bool Init(WeaponID id);

    // 武器の設定に従って個体差を付ける
    bool InitRandom(
        WeaponID id,
        std::mt19937& random);

    bool IsValid() const;
    WeaponID GetID() const;

    const WeaponStats& GetStats() const;

    // 発射依頼を出力先へ追加する
    bool CreateShots(
        const DirectX::XMFLOAT3& position,
        const DirectX::XMFLOAT3& forward,
        std::vector<ShotRequest>& output);

    //リロード処理
    bool StartReload();                     // 満タン、予備弾倉無し、リロード中ならfalse 
    void UpdateReload(float deltaTime);     // リロード完了したら弾をほじゅうする
    void CancelReload();                    // 持ち替え、リロードキャンセルに使用
    bool IsReloading()const;                // リロードしているか
    void SetInfiniteReserve();
	bool IsMagazineEmpty()const;                     // 弾倉が空かどうか

    // 弾切れ判定
    bool IsOutofAmmo() const;
	int GetLoadedAmmo() const;
	int GetReserveAmmo() const;
	bool HasInfiniteReserve() const;

private:
    WeaponID m_id = WeaponID::Count;
    WeaponStats m_stats{};

	int m_loadedAmmo = 0;   // 現在装填されている弾数
	int m_reserveAmmo = 0;  // 所持している予備弾数
	bool m_infiniteReserveAmmo = false; // 予備弾数が無限かどうか 初期武器はtrue
	float m_reloadTimer = 0.0f; // リロード中の残り時間（秒）
};