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

// 確認用
#include "ConversationText.h"

namespace
{
	ConversationText conversation;
    const char* TEST_MESSAGE = u8"TypeWriter Test. \n" u8"これは会話テストです。";
}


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
    if (!fontManager.LoadFont("Default", "Font/ContiNeue2P-1.0.1.otf"))  return E_FAIL;
	if (!TextRenderer::Instance().Init(width, height)) return E_FAIL;
	conversation.SetText(TEST_MESSAGE);
	conversation.SetSpeed(0.08f);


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

    if (InputManager::Instance().IsTrigger(InputAction::Fire))
    {
        if(!conversation.IsFinished())
			conversation.ShowAll();
        else
			conversation.SetText(TEST_MESSAGE);
    }
	conversation.Update(1.0f / fFPS);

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
    text.SetFontSize(28);
	text.SetMaxWidth(800);
    conversation.Draw(100, 100, {1.0f,0.0f,1.0f,1.0f});
	text.SetMaxWidth(0);


    // 恒久的に必要
    text.Flush();	


    EndDebugGui();
    EndDrawDirectX();
}
