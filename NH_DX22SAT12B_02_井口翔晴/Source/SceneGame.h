#pragma once
#include "Scene.h"
#include "Camera.h"
#include "GameCamera.h"
#include "Ground.h"

#include "Player.h"
#include "PlayerInput.h"
#include "BulletManager.h"

#include "DungeonMap.h"
#include "DungeonRenderer.h"

#include "RunState.h"
#include "RunStartConfig.h"

#include "EnemyManager.h"
#include "DropManager.h"

#include "FloorRule.h"
#include "FloorWorld.h"

#include "CombatSystem.h"

#include "GameHUD.h"
#include "GameMenu.h"
#include "WeaponStatusWindow.h"
#include "MenuRenderer.h"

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
    friend class SuspendSystem;
public:
    explicit SceneGame(const RunStartConfig& config, bool buildFirstFloor = true);
    ~SceneGame() override;
    void Update() override;
    void Draw() override;

private:
    bool m_initialized = false;
    GameCamera m_camera;

    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_elapsed = 0.0f;

    float m_deadTimer = 0.0f;
private:
    Player m_player;
	PlayerInput m_playerInput;
    Ground m_ground;
    EnemyManager m_enemies;
    DropManager m_drops;
	BulletManager m_playerBullets;
	BulletManager m_enemyBullets;


	CombatSystem m_combat;

    GameHUD m_hud;

#ifdef _DEBUG

	DebugWallTest m_wallTest;
	DungeonDebugView m_dungeonView;

#endif

private:
    GameMenu m_menu;
	MenuRenderer m_menuRenderer;

private:
    WeaponStatusWindow m_weaponStatusWindow;

private:
	FloorRule m_floorRule;
    FloorWorld m_floorWorld;

private:
    RunState m_run;

    void StartFloor(int floor);
	void StartRestFloor();
    void EnterArea(const FloorRule& rule);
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
	bool m_stairsUnlocked = true;
	GuidePrompt m_guidePrompt = GuidePrompt::None;

};
