#pragma once
#include "Scene.h"
#include "Camera.h"
#include "InputController.h"

class DemoCamera final : public Camera
{
public:
    DemoCamera();
    void Update() override {}
};

class SceneGame final : public Scene
{
public:
    SceneGame();
    ~SceneGame() override;
    void Update() override;
    void Draw() override;
private:
    DemoCamera m_camera;
    InputController m_controller{0};
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_elapsed = 0.0f;
};
