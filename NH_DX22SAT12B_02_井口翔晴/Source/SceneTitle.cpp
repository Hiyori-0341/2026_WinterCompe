#include "SceneTitle.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "Defines.h"
#include <cmath>

SceneTitle::SceneTitle()
{
    const unsigned int pixel = 0xffffffff;
    m_white.Create(DXGI_FORMAT_R8G8B8A8_UNORM, 1, 1, &pixel);
}

void SceneTitle::Update()
{
    m_elapsed += 1.0f / fFPS;

    if (InputManager::Instance()
        .IsTrigger(InputAction::Decide))
    {
        SceneManager::Instance()
            .RequestChange(SceneType::Town);
    }
}

void SceneTitle::Draw()
{
    m_panel.DrawSprite(m_white, {0.0f, 50.0f}, {480.0f, 12.0f}, 0.8f);
    m_panel.DrawSprite(m_white, {0.0f, -20.0f}, {90.0f, 60.0f},
        0.4f + 0.4f * std::sin(m_elapsed * 3.0f));
}
