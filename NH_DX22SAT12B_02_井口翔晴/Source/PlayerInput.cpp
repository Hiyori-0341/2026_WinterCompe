#include "PlayerInput.h"
#include "Camera.h"
#include "Geometory.h"
#include "DirectX.h"
#include <algorithm>
#include <cmath>

void PlayerInput::Reset()
{
	m_offset = {};
	m_target = {};
	m_device = AimDevice::Controller;
	m_valid = false;
}

void PlayerInput::Update(
    const AimSample& input,
    const Camera& camera,
    const DirectX::XMFLOAT3& playerPos,
    float deltaTime)
{
    if (!input.active || !std::isfinite(deltaTime) || deltaTime < 0.0f)
    {
        Reset();
        m_target = playerPos;
        return;
    }

    const auto eye = camera.GetPos();
    const auto look = camera.GetLook();
    float fx = look.x - eye.x;
    float fz = look.z - eye.z;
    const float forwardLength = std::sqrt(fx * fx + fz * fz);
    if (forwardLength > 0.0001f)
    {
        fx /= forwardLength;
        fz /= forwardLength;
    }
    else
    {
        fx = 0.0f;
        fz = 1.0f;
    }

    // Ground-plane camera basis: right = (fz, -fx).
    const float rx = fz;
    const float rz = -fx;
    const auto mouse = input.mouseDelta;
    const bool mouseMoved = mouse.x != 0.0f || mouse.y != 0.0f;
    auto stick = input.rightStick; // already dead-zone adjusted
    const float stickLength = std::sqrt(stick.x * stick.x + stick.y * stick.y);
    if (stickLength > 1.0f)
    {
        stick.x /= stickLength;
        stick.y /= stickLength;
    }

    if (mouseMoved)
    {
        if (m_device != AimDevice::Mouse)
        {
            m_offset = {};
        }

        m_device = AimDevice::Mouse;

        m_offset.x +=
            (rx * mouse.x - fx * mouse.y)
            * MOUSE_SENSITIVITY;

        m_offset.y +=
            (rz * mouse.x - fz * mouse.y)
            * MOUSE_SENSITIVITY;
    }
    else if (
        stickLength > 0.0f ||
        m_device == AimDevice::Controller)
    {
        m_device = AimDevice::Controller;

        m_offset.x =
            (rx * stick.x + fx * stick.y) * RADIUS;

        m_offset.y =
            (rz * stick.x + fz * stick.y) * RADIUS;
    }

    // マウスが静止している場合は、m_offsetを変更しない
    const float distance = std::sqrt(
        m_offset.x * m_offset.x
        + m_offset.y * m_offset.y);

    if (distance > RADIUS)
    {
        m_offset.x *= RADIUS / distance;
        m_offset.y *= RADIUS / distance;
    }

    m_target = {
        playerPos.x + m_offset.x,
        playerPos.y,
        playerPos.z + m_offset.y
    };

    m_valid = true;
}

void PlayerInput::Draw(
    const Camera & camera,
    const DirectX::XMFLOAT3 & playerPos) const
{
    if (!m_valid) return;
    DirectX::XMFLOAT4X4 world;
    DirectX::XMStoreFloat4x4(&world, DirectX::XMMatrixIdentity());
    Geometory::SetWorld(world);
    Geometory::SetView(camera.GetViewMatrix());
    Geometory::SetProjection(camera.GetProjectionMatrix());
    SetDepthTest(true);
    SetBlendMode(BLEND_NONE);
    constexpr int SEGMENTS = 64;
    const float y = playerPos.y + 0.05f;
    for (int i = 0; i < SEGMENTS; ++i)
    {
        const float a = DirectX::XM_2PI * static_cast<float>(i) / SEGMENTS;
        const float b = DirectX::XM_2PI * static_cast<float>(i + 1) / SEGMENTS;
        Geometory::AddLine(
            { playerPos.x + std::cos(a) * RADIUS, y, playerPos.z + std::sin(a) * RADIUS },
            { playerPos.x + std::cos(b) * RADIUS, y, playerPos.z + std::sin(b) * RADIUS },
            { 0.4f, 0.8f, 1.0f, 1.0f });
    }
    constexpr float SIZE = 0.12f;
    const DirectX::XMFLOAT4 color{ 1.0f, 0.8f, 0.1f, 1.0f };
    Geometory::AddLine({ m_target.x - SIZE, y + 0.01f, m_target.z },
        { m_target.x + SIZE, y + 0.01f, m_target.z }, color);
    Geometory::AddLine({ m_target.x, y + 0.01f, m_target.z - SIZE },
        { m_target.x, y + 0.01f, m_target.z + SIZE }, color);
    Geometory::DrawLines();
}

const DirectX::XMFLOAT3& PlayerInput::GetTarget() const
{
	return m_target;
}

bool PlayerInput::IsValid() const
{
    return m_valid;
}

float PlayerInput::GetRadius() const
{
    return RADIUS;
}
