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
