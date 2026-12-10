#include "DebugWallTest.h"

#ifdef _DEBUG

#include "GameCamera.h"
#include "Geometory.h"
#include "DirectX.h"
#include "DebugGui.h"
#include "imgui.h"
#include <cmath>

namespace
{
	// 見え方を計算するための仮の値。モデルの大きさに合わせて調整する
	constexpr float kPlayerHeight = 1.0f;	// プレイヤーの高さ(m)
	constexpr float kPlayerRadius = 0.5f;	// 壁に接したときの、壁からプレイヤーの中心までの距離(m)

	float Clamp01(float v)
	{
		if (v < 0.0f) return 0.0f;
		if (v > 1.0f) return 1.0f;
		return v;
	}
}

DebugWallTest::DebugWallTest()
{
	BuildLayout();
}

void DebugWallTest::BuildLayout()
{
	m_tiles.clear();

	// 外周: x = -8〜8, z = -6〜6 の長方形
	for (int x = -8; x <= 8; ++x)
	{
		m_tiles.push_back({ static_cast<float>(x), -6.0f });
		m_tiles.push_back({ static_cast<float>(x),  6.0f });
	}
	for (int z = -5; z <= 5; ++z)
	{
		m_tiles.push_back({ -8.0f, static_cast<float>(z) });
		m_tiles.push_back({ 8.0f, static_cast<float>(z) });
	}

	// プレイヤーの手前(南)の壁: 北側に立つと壁に隠れるかを見る
	for (int x = -3; x <= 3; ++x)
	{
		m_tiles.push_back({ static_cast<float>(x), -2.0f });
	}

	// プレイヤーの奥(北)の壁: カメラから見て壁の上面と手前の面がどう見えるかを見る
	for (int x = -2; x <= 2; ++x)
	{
		m_tiles.push_back({ static_cast<float>(x), 3.0f });
	}

	// 柱
	m_tiles.push_back({ -5.0f, 0.0f });
	m_tiles.push_back({ 5.0f, 0.0f });
	m_tiles.push_back({ -5.0f, 3.0f });
	m_tiles.push_back({ 5.0f, 3.0f });
}

void DebugWallTest::ReadFromCamera(const GameCamera& camera)
{
	// カメラの位置は、注視点から見て (0, 高さ, 奥行き) のずれで決まっている
	const DirectX::XMFLOAT3 offset = camera.GetOffset();

	m_distance = std::sqrt(offset.y * offset.y + offset.z * offset.z);
	m_pitchDeg = DirectX::XMConvertToDegrees(std::atan2(offset.y, -offset.z));

	m_initialDistance = m_distance;
	m_initialPitchDeg = m_pitchDeg;
}

void DebugWallTest::ApplyToCamera(GameCamera& camera) const
{
	const float pitch = DirectX::XMConvertToRadians(m_pitchDeg);

	camera.SetOffset({
		0.0f,
		m_distance * std::sin(pitch),
		-m_distance * std::cos(pitch) });
}

void DebugWallTest::Update(GameCamera& camera)
{
	if (!m_initialized)
	{
		ReadFromCamera(camera);
		m_initialized = true;
	}

	// F1でデバッグGUIを隠している間は、設定をそのままにして操作だけ受け付けない
	if (s_showDebugGui)
	{
		ImGui::Begin("Wall / Camera Test");

		ImGui::Checkbox("Show walls", &m_showWalls);
		ImGui::SliderFloat("Wall height (m)", &m_wallHeight, 0.2f, 3.0f);
		ImGui::SliderFloat("Camera pitch (deg)", &m_pitchDeg, 30.0f, 80.0f);
		ImGui::SliderFloat("Camera distance", &m_distance, 8.0f, 20.0f);

		if (ImGui::Button("Reset camera"))
		{
			m_pitchDeg = m_initialPitchDeg;
			m_distance = m_initialDistance;
		}

		// 壁の北側(カメラから見て奥)で、壁に隠れる範囲を求める。
		// 視線は仰角の分だけ下向きなので、高さhの壁は、壁の奥 h / tan(仰角) の地面を隠す。
		const float tanPitch = std::tan(DirectX::XMConvertToRadians(m_pitchDeg));
		const float hiddenRange = m_wallHeight / tanPitch;

		// プレイヤーが壁のすぐ奥に立ったとき、どの高さより下が隠れるか
		const float hiddenBelow = m_wallHeight - kPlayerRadius * tanPitch;
		const float visibleRatio = Clamp01(1.0f - hiddenBelow / kPlayerHeight);

		ImGui::Separator();
		ImGui::Text("Ground hidden behind a wall: %.2f m", hiddenRange);
		ImGui::Text("Player (%.1f m tall) next to a wall: %.0f%% visible",
			kPlayerHeight, visibleRatio * 100.0f);

		ImGui::End();
	}

	ApplyToCamera(camera);
}

void DebugWallTest::Draw(const Camera& camera)
{
	if (!m_showWalls) return;

	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());
	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);

	for (const DirectX::XMFLOAT2& tile : m_tiles)
	{
		// 1m四方の箱を、高さだけ伸ばして、地面(y=0)の上に立てる
		DirectX::XMFLOAT4X4 world;
		DirectX::XMStoreFloat4x4(&world, DirectX::XMMatrixTranspose(
			DirectX::XMMatrixScaling(1.0f, m_wallHeight, 1.0f) *
			DirectX::XMMatrixTranslation(tile.x, m_wallHeight * 0.5f, tile.y)));

		Geometory::SetWorld(world);
		Geometory::DrawBox();
	}
}

#endif // _DEBUG