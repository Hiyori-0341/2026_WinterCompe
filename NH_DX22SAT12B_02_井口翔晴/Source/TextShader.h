#ifndef __TEXT_SHADER_H_
#define __TEXT_SHADER_H_

#include "Shader.h"
#include "Texture.h"

// 文字描画専用のシェーダー
class TextShader
{
public:
	TextShader();
	~TextShader();

	bool Init();
	void UnInit();

	// 画面サイズ(px) 頂点のピクセル座標をクリップ座標へ変換するために必要
	void SetScreenSize(float width, float height);
	void SetTexture(Texture* texture);
	void Bind();

private:
	VertexShader* m_pVS;
	PixelShader* m_pPS;
};

#endif