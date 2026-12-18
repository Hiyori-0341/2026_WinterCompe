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
#include "TextRenderer.h"
#include <DirectXMath.h>
#include <cstdio>
#include <string>

namespace { bool graphicsReady=false, resourcesReady=false, guiReady=false; }

HRESULT Init(HWND hWnd, UINT width, UINT height)
{
    HRESULT hr = InitDirectX(hWnd, width, height, false);
    if (FAILED(hr)) return hr;
    graphicsReady = true;
    Geometory::Init();
    Sprite::Init();
    ShaderList::Init();
    resourcesReady = true;

	FontManager& fontManager = FontManager::Instance();

	if (!fontManager.Init())    return E_FAIL;

    // 動作確認用
    if (!fontManager.LoadFont("Default", "C:/Windows/Fonts/meiryo.ttc"))  return E_FAIL;
	if (!TextRenderer::Instance().Init(width, height)) return E_FAIL;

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


    TextRenderer::Instance().UnInit();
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

    // 確認用
    TextRenderer& text = TextRenderer::Instance();
    text.SetFontSize(32);
    text.SetCharacterSpacing(0.0f);
    text.SetLineSpacing(0.0f);
    text.SetMaxWidth(0.0f);
    text.DrawString(u8"Hello World!\n\u3053\u3093\u306b\u3061\u306f\u3001\u4e16\u754c", 100.0f, 100.0f);

    text.SetFontSize(20);
    text.SetCharacterSpacing(2.0f);
    text.SetMaxWidth(300.0f);
    text.DrawString(u8"This is a long sentence that should wrap at 300 pixels wide.",
        100.0f, 250.0f, DirectX::XMFLOAT4(1.0f, 0.8f, 0.2f, 1.0f));

    text.Flush();	// 恒久的に必要


    EndDebugGui();
    EndDrawDirectX();
}
