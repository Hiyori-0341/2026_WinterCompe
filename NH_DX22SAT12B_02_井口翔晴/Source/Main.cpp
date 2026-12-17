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
#include <cstdio>
#include <string>

namespace { bool graphicsReady=false, resourcesReady=false, guiReady=false; }


void TestGlyphCache()
{
    FontManager& fm = FontManager::Instance();
    if (!fm.LoadFont("Test", "C:/Windows/Fonts/meiryo.ttc"))
    {
        OutputDebugStringA("Test: font load failed.\n");
        return;
    }

    GlyphCache cache;

    // 「あ」「A」「空白」「漢」
    const uint32_t tests[] = { 0x3042, 0x0041, 0x0020, 0x6F22 };
    for (uint32_t cp : tests)
    {
        GlyphData g;
        if (!cache.GetGlyph("Test", 32, cp, g))
        {
            OutputDebugStringA("Test: GetGlyph failed.\n");
            continue;
        }
        char buf[256];
        sprintf_s(buf,
            "Glyph U+%04X: size=(%.0f,%.0f) bearing=(%.0f,%.0f) adv=%.1f uv=(%.4f,%.4f)-(%.4f,%.4f) page=%d\n",
            cp, g.size.x, g.size.y, g.bearing.x, g.bearing.y, g.advance,
            g.uvMin.x, g.uvMin.y, g.uvMax.x, g.uvMax.y, g.page);
        OutputDebugStringA(buf);
    }

    // キャッシュが効いているかの確認
    GlyphData g;
    size_t c0 = cache.GetCachedCount();
    cache.GetGlyph("Test", 32, 0x3042, g); // 同じ文字・同じサイズ
    size_t c1 = cache.GetCachedCount();
    cache.GetGlyph("Test", 16, 0x3042, g); // 同じ文字・別サイズ
    size_t c2 = cache.GetCachedCount();

    char buf[128];
    sprintf_s(buf, "Cache count: %zu -> %zu -> %zu (pages=%d)\n", c0, c1, c2, cache.GetPageCount());
    OutputDebugStringA(buf);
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
	TestGlyphCache();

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
    EndDebugGui();
    EndDrawDirectX();
}
