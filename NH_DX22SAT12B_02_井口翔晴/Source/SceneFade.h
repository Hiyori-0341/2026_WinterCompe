#pragma once
#include "Shader.h"
#include <memory>

class SceneFade
{
private:
	// アニメーション用のデータ 
	int  m_animeFrame; // 現在の経過時間 
	int  m_maxFrame;  // 最大アニメーション時間 
	bool  m_isFadeOut;  // フェードアウトフラグ 
	bool m_isActive;

	// フェード専用シェーダー
	std::unique_ptr<PixelShader> m_fadePS;

public:
	SceneFade();
	~SceneFade();
	bool Init();
	void Uninit();
	void Update();
	void Draw();

	// フェード処理のスタート 
	void Start(float time, bool isOut);

	// フェードが終了したか 
	bool IsFinish();

	// フェードアウトかどうか 
	bool IsFadeOut();
};