#include "WeaponStatusWindow.h"
#include "MenuRenderer.h"

#include <iomanip>
#include <sstream>
#include <string>

namespace
{
    std::string Number(float value)
    {
        std::ostringstream stream;

        stream << std::fixed
            << std::setprecision(2)
            << value;

        return stream.str();
    }

    void DrawWeapon(
        MenuRenderer& renderer,
        const WeaponInstance& weapon,
        float x,
        float y,
        const char* heading)
    {
        renderer.DrawLabel(heading, { x, y });

        const auto* data =
            FindWeaponData(weapon.GetID());

        if (!data || !weapon.IsValid())
        {
            renderer.DrawLabel(
                u8"‘•”õ‚È‚µ",
                { x, y + 36.0f });

            return;
        }

        const auto& stats = weapon.GetStats();

        renderer.DrawLabel(
            data->name,
            { x, y + 36.0f });

        const std::string rows[] = {
            std::string(u8"UŒ‚—Í / ’e: ")
                + Number(stats.damage),

            std::string(u8"”­ËŠÔŠu: ")
                + Number(stats.fireInterval)
                + u8" •b",

            std::string(u8"’e‘¬: ")
                + Number(stats.bulletSpeed),

            std::string(u8"“¯”­Ë”: ")
                + std::to_string(data->projectileCount),

            std::string(u8"‘•“U”: ")
                + std::to_string(weapon.GetLoadedAmmo())
                + " / "
                + std::to_string(stats.magazineSize),

             std::string(u8"—\”õ’e”: ")
               + (weapon.HasInfiniteReserve()
                   ? std::string(u8"‡")
                   : std::to_string(weapon.GetReserveAmmo())),
            
            std::string(u8"ƒŠƒ[ƒhŠÔ: ")
                + Number(stats.reloadTime)
                + u8"•b"

        };

        for (int i = 0; i < std::size(rows); ++i)
        {
            renderer.DrawLabel(
                rows[i],
                {
                    x,
                    y + 82.0f
                        + 28.0f * static_cast<float>(i)
                },
                20);
        }
    }
}

void WeaponStatusWindow::OpenComparison(
    const WeaponInstance& equipped,
    const WeaponInstance& ground)
{
    m_equipped = equipped;
    m_ground = ground;

    m_open = true;
    m_comparison = true;

    // Œë‘€ì‚ÅŒğŠ·‚µ‚È‚¢‚æ‚¤AÅ‰‚ÍuE‚í‚È‚¢v
    m_pick = false;
}

void WeaponStatusWindow::OpenEquipment(
    const WeaponInstance& equipped,
    const StatusDisplayInfo& info)
{
    m_equipped = equipped;
    m_info = info;

    m_open = true;
    m_comparison = false;
}

void WeaponStatusWindow::Close()
{
    m_open = false;
}

bool WeaponStatusWindow::IsOpen() const
{
    return m_open;
}

std::optional<bool> WeaponStatusWindow::Update(
    const MenuInput& input)
{
    if (!m_open || !m_comparison)
    {
        return std::nullopt;
    }

    if (input.cancel || input.toggle)
    {
        Close();
        return false;
    }

    if (input.decide)
    {
        const bool pick = m_pick;

        Close();
        return pick;
    }

    if (input.up != input.down)
    {
        m_pick = !m_pick;
    }

    return std::nullopt;
}

void WeaponStatusWindow::Draw(
    MenuRenderer& renderer) const
{
    if (!m_open || !renderer.IsReady())
    {
        return;
    }

    renderer.BeginWindow();

    renderer.DrawPanel({
        340.0f,
        110.0f,
        880.0f,
        490.0f
        });

    renderer.DrawLabel(
        m_comparison
        ? u8"•Ší‚Ì”äŠr"
        : u8"ƒXƒe[ƒ^ƒXE‘•”õ",
        { 370.0f, 130.0f });

    DrawWeapon(
        renderer,
        m_equipped,
        380.0f,
        180.0f,
        u8"‘•”õ’†");

    if (m_comparison)
    {
        DrawWeapon(
            renderer,
            m_ground,
            800.0f,
            180.0f,
            u8"’n–Ê‚Ì•Ší");

        renderer.DrawLabel(
            u8"F / Y: ‘•”õ’†‚Ì•Ší‚ÆŒğŠ·",
            { 380.0f, 500.0f },
            20);

        renderer.DrawLabel(
            u8"—£‚ê‚é‚Æ•\¦‚ğ•Â‚¶‚Ü‚·",
            { 380.0f, 540.0f },
            18);
    }
    else
    {
        const std::string capacity =
            m_info.itemCapacity
            ? std::to_string(*m_info.itemCapacity)
            : std::string(u8"ãŒÀ–¢İ’è");

        const std::string money =
            m_info.money
            ? std::to_string(*m_info.money)
            : std::string("--");

        renderer.DrawLabel(
            std::string(u8"Š•i: ")
            + std::to_string(m_info.itemCount)
            + " / "
            + capacity,
            { 800.0f, 220.0f },
            20);

        renderer.DrawLabel(
            std::string(u8"‚¨‹à: ") + money,
            { 800.0f, 260.0f },
            20);

        renderer.DrawLabel(
            u8"Esc / B: –ß‚é",
            { 380.0f, 570.0f },
            18);
    }

    renderer.EndWindow();
}