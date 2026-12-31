#pragma once

#include <string>

#include "Scene.h"
#include "MenuRenderer.h"
#include "InventoryWindow.h"

class SceneWarehouse final : public Scene
{
public:
    SceneWarehouse();

    void Update() override;
    void Draw() override;

private:
    const Inventory& GetSource() const;

    MenuRenderer m_renderer;
    InventoryWindow m_list;

    // 0: あずける、1: ひきだす
    int m_modeIndex = 0;

    // false: 操作選択、true: アイテム選択
    bool m_browsing = false;

    std::string m_message;
};