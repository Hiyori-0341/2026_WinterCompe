#include "SceneResult.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "TextRenderer.h"
#include "TextStyle.h"
#include "Defines.h"
#include <string>

namespace
{
	constexpr float INPUT_DELAY = 0.5f;
	const char* TXT_CLEARED = u8"探索成功";
	const char* TXT_RETURNED = u8"帰還";
	const char* TXT_FLOOR = u8"到達階層";
	const char* TXT_CARRIED = u8"持ち帰ったアイテム";
	const char* TXT_NONE = u8"なし";
	const char* TXT_HINT = u8"ENTER / A: 地上へ戻る    Esc / B: タイトル";

	float DrawMaterialList(const Inventory& inventory, float cx, float y)
	{
		constexpr float HALF_WIDTH = 220.0f;
		constexpr float ROW_HEIGHT = 40.0f;

		TextRenderer& text = TextRenderer::Instance();
		TextStyle left;
		left.enableShadow = true;
		TextStyle right = left;
		right.align = TextAlign::Right;

		bool any = false;
		for(size_t i = 0; i < static_cast<size_t>(MaterialID::Count); ++i)
		{
			const MaterialID id = static_cast<MaterialID>(i);
			const int count = inventory.GetMaterialCount(id);

			if (count <= 0) continue;
			any = true;

			text.DrawString(GetMaterialInfo(id).name, cx - HALF_WIDTH, y, left);
			text.DrawString("x " + std::to_string(count), cx + HALF_WIDTH, y, right);

			y += ROW_HEIGHT;
		}

		if ( !any)
		{
			TextStyle center;
			center.align = TextAlign::Center;
			text.DrawString(TXT_NONE, cx, y, center);
			y += ROW_HEIGHT;
		}
		return y;
	}
}

SceneResult::SceneResult()
	: m_elapsed(0.0f)
{
	const unsigned int pixel = 0xffffffff;
	
	m_white.Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &pixel);
	m_result = SceneManager::Instance().GetRunResult();
}

void SceneResult::Update()
{
	m_elapsed += 1.0f / fFPS;
	if (m_elapsed < INPUT_DELAY) return;

	auto& input = InputManager::Instance();
	if (input.IsTrigger(InputAction::Decide))
	{
		SceneManager::Instance()
			.RequestChange(SceneType::Town);
	}
	else if (input.IsTrigger(InputAction::Cancel))
	{
		SceneManager::Instance()
			.RequestChange(SceneType::Title);
	}
}

void SceneResult::Draw()
{
	const float screenW = static_cast<float>(SCREEN_WIDTH);
	const float screenH = static_cast<float>(SCREEN_HEIGHT);
	const float cx = screenW * 0.5f;

	// 背景
	m_panel.DrawSprite(m_white, { 0.0f, 0.0f }, { screenW, screenH },
		DirectX::XMFLOAT4(0.03f, 0.05f, 0.10f, 1.0f));

	// 文字の設定を切り替える(最後に戻す)
	TextRenderer& text = TextRenderer::Instance();
	const int prevSize = text.GetFontSize();
	text.SetCharacterSpacing(0.0f);
	text.SetLineSpacing(0.0f);
	text.SetMaxWidth(0.0f);

	TextStyle center;
	center.enableShadow = true;
	center.align = TextAlign::Center;

	// 見出し
	text.SetFontSize(44);
	text.DrawString(
		m_result.end == RunEnd::Cleared ? TXT_CLEARED : TXT_RETURNED,
		cx, 80.0f, center);

	// 到達階層
	text.SetFontSize(28);
	text.DrawString(
		std::string(TXT_FLOOR) + " " + std::to_string(m_result.reachedFloor),
		cx, 170.0f, center);

	// 持ち帰った素材
	text.DrawString(TXT_CARRIED, cx, 240.0f, center);
	DrawMaterialList(m_result.carried, cx, 290.0f);

	// 操作の案内
	text.SetFontSize(20);
	text.DrawString(TXT_HINT, cx, screenH - 60.0f, center);

	text.SetFontSize(prevSize);
}