#ifndef __TEXT_RENDERER_H__
#define __TEXT_RENDERER_H__

#include <string>
#include <DirectXMath.h>
#include "GlyphCache.h"
#include "TextLayout.h"
#include "TextShader.h"
#include "TextBuffer.h"

// •¶Žš•`‰æƒVƒXƒeƒ€
class TextRenderer
{
public:
	static TextRenderer& Instance();

	bool Init(UINT screenWidth,UINT screenHeight);
	void UnInit();

	void SetFont(const std::string& fontName);
	void SetFontSize(int pixelSize);
	void SetCharacterSpacing(float spacing);
	void SetLineSpacing(float spacing);
	void SetMaxWidth(float width);

	void DrawString(
		const std::string& text, float x, float y,
		const DirectX::XMFLOAT4& color = DirectX::XMFLOAT4(1.0f,1.0f,1.0f,1.0f),
		size_t visibleCount = static_cast<size_t>(-1));

	DirectX::XMFLOAT2 Measure(const std::string& text);

	void Flush();

private:
	TextRenderer();
	~TextRenderer() = default;
	TextRenderer(const TextRenderer&) = delete;
	TextRenderer& operator=(const TextRenderer&) = delete;

private:
	bool m_initialized;
	std::string m_fontName;
	int m_fontSize;

	GlyphCache m_glyphCache;
	TextLayout m_textLayout;
	TextShader m_textShader;
	TextBuffer m_textBuffer;
};

#endif
