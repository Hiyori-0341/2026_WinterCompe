#include "DropManager.h"
#include "Inventory.h"
#include "Camera.h"
#include "Geometory.h"
#include "DirectX.h"
#include <algorithm>
#include <cmath>

namespace
{
    constexpr float DROP_HEIGHT = 0.3f;
    constexpr float ITEM_SIZE = 0.3f;
    constexpr float ITEM_RADIUS = 0.25f;
}

void DropManager::Clear()
{
    m_items.clear();
}

void DropManager::Spawn(const std::vector<DropRequest>& requests)
{
    for (const auto& request : requests)
    {
        DropItem item{};
        item.material = request.material;
        item.pos = DirectX::XMFLOAT3(
            request.pos.x,
            DROP_HEIGHT,
            request.pos.z);

        item.age = 0.0f;

        m_items.push_back(item);
    }
}

void DropManager::Update(float deltaTime, const DirectX::XMFLOAT3& playerPos, float playerRadius, Inventory& inventory)
{
    // åoâﬂéûä‘ÇêiÇﬂÇÈ
    for (auto& item : m_items)
    {
        item.age += deltaTime;
    }

    const float pickupRadius = ITEM_RADIUS + playerRadius;
    const float pickupRadiusSq = pickupRadius * pickupRadius;

    // trueÇï‘ÇµÇΩëfçﬁÇ™çÌèúëÃëÄÇ…Ç»ÇÈ
    const auto pickup = [&](const DropItem& item)
        {
            const float dx = item.pos.x - playerPos.x;
            const float dz = item.pos.z - playerPos.z;
            const float distanceSq = dx * dx + dz * dz;

            if (distanceSq <= pickupRadiusSq)
            {
                inventory.AddMaterial(item.material, 1);
                return true;
            }

            return false;
        };

    m_items.erase(
        std::remove_if(m_items.begin(), m_items.end(), pickup),
        m_items.end());
}

void DropManager::Draw(const Camera& camera)const
{
    Geometory::SetView(camera.GetViewMatrix());
    Geometory::SetProjection(camera.GetProjectionMatrix());

    SetDepthTest(true);
    SetBlendMode(BLEND_NONE);

    // ï`âÊ
    for (const auto& item : m_items)
    {
        const float y =
            item.pos.y + std::sin(item.age * 3.0f) * 0.05f;

        const DirectX::XMMATRIX scale =
            DirectX::XMMatrixScaling(ITEM_SIZE, ITEM_SIZE, ITEM_SIZE);

        const DirectX::XMMATRIX rotation =
            DirectX::XMMatrixRotationY(item.age * 2.0f);

        const DirectX::XMMATRIX translation =
            DirectX::XMMatrixTranslation(item.pos.x, y, item.pos.z);

        DirectX::XMFLOAT4X4 world;
        DirectX::XMStoreFloat4x4(
            &world,
            DirectX::XMMatrixTranspose(scale * rotation * translation));

        Geometory::SetWorld(world);
        Geometory::DrawBox();
    }
}

int DropManager::GetCount() const
{
    return static_cast<int>(m_items.size());
}
