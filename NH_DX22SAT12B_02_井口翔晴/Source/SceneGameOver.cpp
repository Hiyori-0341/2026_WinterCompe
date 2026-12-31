#include "SceneGameOver.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "Defines.h"
#include <cmath>

namespace
{
	constexpr float INPUT_DELAY = 0.5f;
}

SceneGameOver::SceneGameOver()
{
	const unsigned int pixel = 0xffffffff;
	m_white.Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &pixel);
}

void SceneGameOver::Update()
{
	m_elapsed += 1.0f / fFPS;
	if (m_elapsed < INPUT_DELAY) return;

	auto& input = InputManager::Instance();

	// リトライ
	if (input.IsTrigger(InputAction::Decide))
	{
		SceneManager::Instance()
			.RequestChange(SceneType::Town);

		return;
	}

	// タイトルに戻る
	if (input.IsTrigger(InputAction::Cancel))
	{
		SceneManager::Instance()
			.RequestChange(SceneType::Title);
	}
}

void SceneGameOver::Draw()
{
	// 画面全体を塗る
	m_panel.DrawSprite(
		m_white,
		{ 0.0f,0.0f },
		{ static_cast<float>(SCREEN_WIDTH),static_cast<float>(SCREEN_HEIGHT) },
		DirectX::XMFLOAT4(0.30f, 0.02f, 0.02f, 1.0f)
	);

	// 中央に四角を点滅させる
	m_panel.DrawSprite(
		m_white,
		{ 0.0f, 0.0f },
		{ 90.0f, 60.0f },
		0.4f + 0.4f * std::sin(m_elapsed * 3.0f));
}