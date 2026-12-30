#include "DropManager.h"
#include "Inventory.h"
#include "Camera.h"
#include "Geometory.h"
#include "DirectX.h"
#include <algorithm>
#include <cmath>
#include <utility>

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

void DropManager::Spawn(
    const std::vector<DropRequest>& requests)
{
    for (const auto& request : requests)
    {
        DropItem drop{};

        drop.id = m_nextDropID++;

        drop.item = request.item;

        drop.pos = {
            request.pos.x,
            DROP_HEIGHT,
            request.pos.z
        };

        drop.age = 0.0f;

        m_items.push_back(drop);
    }
}

void DropManager::Update(
    float deltaTime,
    const DirectX::XMFLOAT3& playerPos,
    float playerRadius,
    Inventory& inventory)
{
    for (auto& drop : m_items)
    {
        drop.age += deltaTime;
    }

    const float pickupRadius =
        ITEM_RADIUS + playerRadius;

    const float pickupRadiusSq =
        pickupRadius * pickupRadius;

    const auto pickup = [&](const DropItem& drop)
        {
            // ïêäÌÇÕÉ{É^ÉìëÄçÏÇ≈åä∑Ç∑ÇÈ
            if (std::holds_alternative<WeaponInstance>(
                drop.item))
            {
                return false;
            }

            const float dx =
                drop.pos.x - playerPos.x;

            const float dz =
                drop.pos.z - playerPos.z;

            if (dx * dx + dz * dz > pickupRadiusSq)
            {
                return false;
            }

            if (const auto* material =
                std::get_if<MaterialID>(&drop.item))
            {
                const auto index =
                    static_cast<std::size_t>(*material);

                if (index >=
                    static_cast<std::size_t>(MaterialID::Count))
                {
                    return false;
                }

                inventory.AddMaterial(*material, 1);
                return true;
            }

            if (const auto* consumable =
                std::get_if<ConsumableID>(&drop.item))
            {
                if (!FindConsumableData(*consumable))
                {
                    return false;
                }

                inventory.AddConsumable(*consumable, 1);
                return true;
            }

            return false;
        };

    m_items.erase(
        std::remove_if(
            m_items.begin(),
            m_items.end(),
            pickup),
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

bool DropManager::TryExchangeWeapon(
    const DirectX::XMFLOAT3& playerPos,
    float playerRadius,
    WeaponInstance& equipped)
{
    if (!equipped.IsValid())
    {
        return false;
    }

    const float radius =
        ITEM_RADIUS + playerRadius;

    float nearestDistanceSq = radius * radius;

    DropItem* nearest = nullptr;

    for (auto& drop : m_items)
    {
        const auto* weapon =
            std::get_if<WeaponInstance>(&drop.item);

        if (!weapon || !weapon->IsValid())
        {
            continue;
        }

        const float dx =
            drop.pos.x - playerPos.x;

        const float dz =
            drop.pos.z - playerPos.z;

        const float distanceSq =
            dx * dx + dz * dz;

        if (distanceSq <= nearestDistanceSq)
        {
            nearestDistanceSq = distanceSq;
            nearest = &drop;
        }
    }

    if (!nearest)
    {
        return false;
    }

    auto& groundWeapon =
        std::get<WeaponInstance>(nearest->item);

    std::swap(groundWeapon, equipped);

    nearest->age = 0.0f;

    return true;
}

std::optional<NearbyWeapon>
DropManager::FindNearbyWeapon(
    const DirectX::XMFLOAT3& playerPos,
    float playerRadius) const
{
    const float radius =
        ITEM_RADIUS + playerRadius;

    float nearestDistanceSq = radius * radius;
    std::optional<NearbyWeapon> result;

    for (const auto& drop : m_items)
    {
        const auto* weapon =
            std::get_if<WeaponInstance>(&drop.item);

        if (!weapon || !weapon->IsValid())
        {
            continue;
        }

        const float dx = drop.pos.x - playerPos.x;
        const float dz = drop.pos.z - playerPos.z;
        const float distanceSq = dx * dx + dz * dz;

        if (distanceSq <= nearestDistanceSq)
        {
            nearestDistanceSq = distanceSq;
            result = NearbyWeapon{ drop.id, *weapon };
        }
    }

    return result;
}

bool DropManager::ExchangeWeapon(
    DropID id,
    const DirectX::XMFLOAT3& playerPos,
    float playerRadius,
    WeaponInstance& equipped)
{
    if (!equipped.IsValid())
    {
        return false;
    }

    const float radius =
        ITEM_RADIUS + playerRadius;

    for (auto& drop : m_items)
    {
        if (drop.id != id)
        {
            continue;
        }

        auto* weapon =
            std::get_if<WeaponInstance>(&drop.item);

        if (!weapon || !weapon->IsValid())
        {
            return false;
        }

        const float dx = drop.pos.x - playerPos.x;
        const float dz = drop.pos.z - playerPos.z;

        if (dx * dx + dz * dz > radius * radius)
        {
            return false;
        }

        std::swap(*weapon, equipped);
        drop.age = 0.0f;

        return true;
    }

    return false;
}