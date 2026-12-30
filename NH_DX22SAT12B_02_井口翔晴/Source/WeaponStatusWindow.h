#pragma once
#include <optional>
#include "WeaponInstance.h"
#include "MenuType.h"
class MenuRenderer;
struct StatusDisplayInfo
{
	// ÉAÉCÉeÉÄÇÃèäéùêî
    int itemCount = 0; 
    std::optional<int> itemCapacity;
    std::optional<int> money;
};

class WeaponStatusWindow
{
public:
    void OpenComparison(const WeaponInstance& equipped, const WeaponInstance& ground);
    void OpenEquipment(const WeaponInstance& equipped, const StatusDisplayInfo& info);
    void Close();
    bool IsOpen() const;
    // nullopt: still open; true: pick; false: decline/cancel.
    std::optional<bool> Update(const MenuInput& input);
    void Draw(MenuRenderer& renderer) const;
private:
    WeaponInstance m_equipped;
    WeaponInstance m_ground;
    StatusDisplayInfo m_info;
    bool m_open = false;
    bool m_comparison = false;
    bool m_pick = false;
};