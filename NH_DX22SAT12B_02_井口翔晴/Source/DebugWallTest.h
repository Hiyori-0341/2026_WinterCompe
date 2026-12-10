#pragma once

// Debugビルド専用の実験用クラス。
// 壁の高さとカメラの仰角を変えながら、プレイヤーがどれだけ壁に隠れるかを確かめる。
// 壁は見た目だけで、当たり判定は無い。ダンジョンの実装後に、このクラスごと削除してよい。
#ifdef _DEBUG

#include <vector>
#include <DirectXMath.h>

class Camera;
class GameCamera;

class DebugWallTest
{
public:
	DebugWallTest();

	// ImGuiの操作を受け取り、カメラの位置に反映する(カメラのUpdateより前に呼ぶ)
	void Update(GameCamera& camera);

	// 壁を描画する
	void Draw(const Camera& camera);

private:
	void BuildLayout();
	void ReadFromCamera(const GameCamera& camera);
	void ApplyToCamera(GameCamera& camera) const;

private:
	std::vector<DirectX::XMFLOAT2> m_tiles;	// 壁1マスの中心(x, z)。1マスは1m四方

	bool m_showWalls = true;
	bool m_initialized = false;

	float m_wallHeight = 1.0f;		// 壁の高さ(m)
	float m_pitchDeg = 38.66f;		// カメラの仰角(度)
	float m_distance = 12.81f;		// 注視点からカメラまでの距離

	// 「元に戻す」ボタン用。最初にカメラから読み取った値
	float m_initialPitchDeg = 38.66f;
	float m_initialDistance = 12.81f;
};

#endif // _DEBUG