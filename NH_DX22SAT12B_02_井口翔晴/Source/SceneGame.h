#pragma once
#include "Scene.h"
#include "Camera.h"
#include "GameCamera.h"
#include "Ground.h"
#include "Player.h"
#include "BulletManager.h"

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
    GameCamera m_camera;

    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_elapsed = 0.0f;

private:
    Player m_player;
    Ground m_ground;
	BulletManager m_bullets;
};
