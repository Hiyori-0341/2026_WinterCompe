#pragma once
#include "Scene.h"
#include "Camera.h"
#include "GameCamera.h"
#include "Ground.h"
#include "Player.h"
#include "BulletManager.h"
#include "Target.h"
#include "GameHUD.h"
#include "DungeonMap.h"
#include "DungeonRenderer.h"
#include "RunState.h"
#include "EnemyManager.h"
#include "DropManager.h"

#ifdef _DEBUG
#include "DebugWallTest.h"
#include "DungeonDebugView.h"
#endif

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
    void CheckBulletHits();
    void CheckBulletWallHits();

private:
    GameCamera m_camera;

    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_elapsed = 0.0f;

    float m_deadTimer = 0.0f;
private:
    Player m_player;
    Ground m_ground;
	BulletManager m_bullets;
    EnemyManager m_enemies;
    DropManager m_drops;

    Target m_target;

    GameHUD m_hud;

#ifdef _DEBUG
	DebugWallTest m_wallTest;
	DungeonDebugView m_dungeonView;
#endif

private:
	DungeonMap m_map;
	DungeonRenderer m_dungeonRenderer;


private:
    RunState m_run;

    void StartFloor(int floor);
    void CheckStairs();

private:
    enum class GuidePrompt
    {
        None,
        Locked,
        Advance,
        Return,
    };

    void DrawGuideText();

	FloorType m_floorType = FloorType::Normal;
	bool m_stairsUnlocked = true;
    int m_gateX = 0;
	int m_gateY = 0;
	GuidePrompt m_guidePrompt = GuidePrompt::None;

};
