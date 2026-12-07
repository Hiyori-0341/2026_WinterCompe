#include "DebugGui.h"
#include "InputManager.h"

// IMGUI
#include "imgui.h"
#include "ImGui/backends/imgui_impl_win32.h"
#include "ImGui/backends/imgui_impl_dx11.h"

namespace
{
    bool s_debugGuiInitialized = false;
}

HRESULT InitDebugGui(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* context)
{
	IMGUI_CHECKVERSION();

	ImGui::CreateContext();
	ImGui::StyleColorsLight();

	if (!ImGui_ImplWin32_Init(hWnd))
	{
		ImGui::DestroyContext();
		return E_FAIL;
	}

	if(!ImGui_ImplDX11_Init(device, context))
	{
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
		return E_FAIL;
	}

	s_debugGuiInitialized = true;
	return S_OK;
}

void UpdateDebugGui()
{
#ifdef _DEBUG
	if(InputManager::Instance().IsTrigger(DebugKey::ToggleDebugGui))
	{
		s_showDebugGui = !s_showDebugGui;
	}
#endif
}

void UninitDebugGui()
{
    // 初期化失敗時にもMainから呼ばれるため、二重終了を防ぐ。
    if (!s_debugGuiInitialized) return;
    s_debugGuiInitialized = false;
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void BeginDebugGui()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void DrawDebugGui()
{
	//有効/無効の切り替え
	if(!s_showDebugGui)
	{
		return;
	}

	// デバッグGUIの描画処理をここに追加
	// FPS表示
	ImGui::Begin("Debug Info");
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
	ImGui::Text("WindowSize: %.0f x %.0f", 
				ImGui::GetIO().DisplaySize.x,
				ImGui::GetIO().DisplaySize.y);

	ImGui::End();

	//操作表示

	return;

}

void EndDebugGui()
{
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
