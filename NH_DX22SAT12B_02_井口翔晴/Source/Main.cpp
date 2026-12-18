#include "Main.h"
#include "DirectX.h"
#include "Geometory.h"
#include "Sprite.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "ShaderList.h"
#include "Sound.h"
#include "DebugGui.h"
#include "Defines.h"
#include "FontManager.h"
#include "GlyphCache.h"
#include "TextBuffer.h"
#include "TextShader.h"
#include <DirectXMath.h>
#include <cstdio>
#include <string>

namespace { bool graphicsReady=false, resourcesReady=false, guiReady=false; }

namespace
{
	GlyphCache g_glyphCache;
	TextBuffer g_textBuffer;
	TextShader g_textShader;
}

void DrawTextTest()
{
    g_textBuffer.Clear();

    const std::wstring text = L"Hello World! \u3053\u3093\u306b\u3061\u306f";	// こんにちは
    const int fontSize = 32;
    float penX = 100.0f;
    const float baseline = 150.0f;
    const DirectX::XMFLOAT4 color(1.0f, 1.0f, 1.0f, 1.0f);

    for (wchar_t ch : text)
    {
        GlyphData g;
        if (!g_glyphCache.GetGlyph("Test", fontSize, static_cast<uint32_t>(ch), g)) continue;

        if (g.page >= 0)	// 空白は画像がないので四角形を作らない
        {
            float x = penX + g.bearing.x;
            float y = baseline - g.bearing.y;	// bearing.yは上向きが正
            g_textBuffer.AddGlyph(g.page, x, y, g.size.x, g.size.y, g.uvMin, g.uvMax, color);
        }
        penX += g.advance;
    }
    g_textBuffer.Update();

    // 文字描画用の状態に切り替える
    SetDepthTest(false);
    SetBlendMode(BLEND_ALPHA);

    g_textShader.Bind();
    for (int i = 0; i < g_textBuffer.GetBatchCount(); ++i)
    {
        g_textShader.SetTexture(g_glyphCache.GetPageTexture(g_textBuffer.GetBatchPage(i)));
        g_textBuffer.Draw(i);
    }

    // 3D描画の状態へ戻す(Draw()の既定値に合わせる)
    SetBlendMode(BLEND_NONE);
    SetDepthTest(true);
}

HRESULT Init(HWND hWnd, UINT width, UINT height)
{
    HRESULT hr = InitDirectX(hWnd, width, height, false);
    if (FAILED(hr)) return hr;
    graphicsReady = true;
    Geometory::Init();
    Sprite::Init();
    ShaderList::Init();
    resourcesReady = true;

	if (!FontManager::Instance().Init())    return E_FAIL;

    // 動作確認用
    FontManager::Instance().LoadFont("Test", "C:/Windows/Fonts/meiryo.ttc");
    if (!g_textShader.Init()) return E_FAIL;
    g_textShader.SetScreenSize(static_cast<float>(width), static_cast<float>(height));
    if (!g_textBuffer.Init()) return E_FAIL;


    InputManager::Instance().SetWindow(hWnd);
    hr = InputManager::Instance().Init();
    if (FAILED(hr)) return hr;
    Sound::Instance().InitSound(); // Audio remains optional.
    hr = InitDebugGui(hWnd, GetDevice(), GetContext());
    if (FAILED(hr)) return hr;
    guiReady = true;
    SetWindowTextA(hWnd, (std::string(APP_TITLE) + " | Enter: start | Esc: title | F1: debug").c_str());
    return SceneManager::Instance().Init() ? S_OK : E_FAIL;
}
void Uninit()
{
    SceneManager::Instance().Shutdown();
    if (guiReady) { UninitDebugGui(); guiReady=false; }
    Sound::Instance().UninitSound();
    InputManager::Instance().UnInit();

    g_textBuffer.UnInit();
    g_textShader.UnInit();
    g_glyphCache.Clear();
    FontManager::Instance().UnInit();


    if (resourcesReady) {
        ShaderList::Uninit();
        Sprite::Uninit();
        Geometory::Uninit();
        resourcesReady=false;
    }
    if (graphicsReady) { UninitDirectX(); graphicsReady=false; }
}
void Update()
{
    InputManager::Instance().Update(1.0f / fFPS);
    UpdateDebugGui();
    Sound::Instance().Update(1.0f / 60.0f);
    BeginDebugGui();
    SceneManager::Instance().Update();
    DrawDebugGui();
}
void Draw()
{
    BeginDrawDirectX();
    SetDepthTest(true);
    SetBlendMode(BLEND_NONE);
    SceneManager::Instance().Draw();
    DrawTextTest();
    EndDebugGui();
    EndDrawDirectX();
}
