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

	    const auto& aim = InputManager::Instance().GetAimInput();
    ImGui::Text("Aim: %s (%s)", aim.valid ? "active" : "inactive",
        aim.device == AimDevice::Mouse ? "mouse" : "controller");
    ImGui::Text("Aim pixel: %.1f, %.1f", aim.pos.x, aim.pos.y);
    //if (aim.valid) {
    //    const ImVec2 origin = ImGui::GetMainViewport()->Pos;
    //    const ImVec2 p(origin.x + aim.pos.x, origin.y + aim.pos.y);
    //    auto* draw = ImGui::GetForegroundDrawList();
    //    const ImU32 color = IM_COL32(255, 220, 80, 255);
    //    draw->AddLine(ImVec2(p.x - 8, p.y), ImVec2(p.x + 8, p.y), color, 2.0f);
    //    draw->AddLine(ImVec2(p.x, p.y - 8), ImVec2(p.x, p.y + 8), color, 2.0f);
    //}

    ImGui::End();

	//操作表示

	return;

}

void EndDebugGui()
{
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
