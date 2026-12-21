#ifndef __TEXT_STYLE_H__
#define __TEXT_STYLE_H__

#include <DirectXMath.h>

// 文字の揃え方
enum class TextAlign
{
	Left,
	Center,
	Right
};

// 文字の見た目
struct TextStyle
{
	DirectX::XMFLOAT4 color = {1.0f,1.0f,1.0f,1.0f};			// 文字色
	TextAlign align = TextAlign::Left;						// 文字揃え

	bool enableShadow = false;									// 影を有効にするか
	DirectX::XMFLOAT4 shadowColor  = { 0.0f,0.0f,0.0f,1.0f };	// 影の色
	DirectX::XMFLOAT2 shadowOffset = { 2.0f,2.0f };				// 影のオフセット
};
#endif