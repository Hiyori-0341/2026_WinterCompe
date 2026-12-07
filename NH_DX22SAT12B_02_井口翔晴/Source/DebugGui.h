#pragma once

#include <windows.h>
#include <d3d11.h>

inline bool s_showDebugGui = true; // デバッグGUIの表示フラグ

HRESULT InitDebugGui(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* context);
void UpdateDebugGui();
void UninitDebugGui();
void BeginDebugGui();
void DrawDebugGui();
void EndDebugGui();


