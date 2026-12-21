#ifndef __CONVERSATION_TEXT_H__
#define __CONVERSATION_TEXT_H__

#include "TextStyle.h"
#include <cstddef>
#include <string>
#include <DirectXMath.h>

/// <summary>
/// 会話文を１文字ずつ表示するためのクラス
/// </summary>
class ConversationText
{
public:
	ConversationText();

	// 文章を登録する
	void SetText(const std::string& text);

	// 1文字当たりの表示時間、0以下の場合は一気に表示する
	void SetSpeed(float secondPerCharacter);

	// 更新
	void Update(float deltaTime);

	// 全文を1度に表示する
	void ShowAll();

	bool   IsFinished() const;
	size_t GetVisibleCount() const;
	size_t GetTotalCount() const;

	void Draw(float x, float y,
		const DirectX::XMFLOAT4& color = DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f)) const;

	void Draw(float x, float y, const TextStyle& style) const;
private:
	std::string m_text;
	size_t m_visibleCount;
	size_t m_totalCount;
	float m_timer;
	float m_secondPerCharacter;
	bool m_isFinished;
};

#endif