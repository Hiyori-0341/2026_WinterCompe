#include "SceneGame.h"
#include "Easing.h"
#include "Input.h"
#include "Geometory.h"
#include "Sound.h"
#include "SceneManager.h"

DemoCamera::DemoCamera()
{
    m_pos = {0.0f, 0.0f, -10.0f};
    m_near = 0.1f;
    m_far = 100.0f;
}

SceneGame::SceneGame()
{
    m_controller.Init();
    // Audio initialization is optional on machines without audio devices.

}

SceneGame::~SceneGame()
{
    m_controller.UnInit();

}

void SceneGame::Update()
{
    if (IsKeyTrigger(VK_ESCAPE)) { SceneManager::Instance().RequestChange(SceneType::Title); return; }
    m_controller.Update();
    const Float2 stick = m_controller.GetLeftStick();
    m_x += (stick.x + (IsKeyPress(VK_RIGHT) ? 1.0f : 0.0f)
        - (IsKeyPress(VK_LEFT) ? 1.0f : 0.0f)) * 3.0f / fFPS;
    m_y += (stick.y + (IsKeyPress(VK_UP) ? 1.0f : 0.0f)
        - (IsKeyPress(VK_DOWN) ? 1.0f : 0.0f)) * 3.0f / fFPS;
    if (IsKeyTrigger('R') || m_controller.IsButtonTrigger(XINPUT_GAMEPAD_A)) {
        m_x = m_y = m_elapsed = 0.0f;
    }
    m_elapsed += 1.0f / fFPS;
    if (m_elapsed >= 2.0f) m_elapsed -= 2.0f;
}

void SceneGame::Draw()
{
    using namespace DirectX;
    Geometory::SetView(m_camera.GetViewMatrix());
    Geometory::SetProjection(m_camera.GetProjectionMatrix());
    XMFLOAT4X4 world;
    XMStoreFloat4x4(&world, XMMatrixIdentity());
    Geometory::SetWorld(world);
    const float phase = m_elapsed <= 1.0f ? m_elapsed : 2.0f - m_elapsed;
    const float radius = Easing::Tween(0.35f, 0.8f, phase, 1.0f, Easing::InOutCubic);
    const XMFLOAT4 color(0.2f, 0.9f, 1.0f, 1.0f);
    const XMFLOAT3 a(m_x - radius, m_y - radius, 0.0f);
    const XMFLOAT3 b(m_x - radius, m_y + radius, 0.0f);
    const XMFLOAT3 c(m_x + radius, m_y + radius, 0.0f);
    const XMFLOAT3 d(m_x + radius, m_y - radius, 0.0f);
    Geometory::AddLine(a, b, color);
    Geometory::AddLine(b, c, color);
    Geometory::AddLine(c, d, color);
    Geometory::AddLine(d, a, color);
    Geometory::DrawLines();
}
