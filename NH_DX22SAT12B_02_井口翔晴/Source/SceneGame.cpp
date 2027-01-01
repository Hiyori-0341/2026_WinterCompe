#include "SceneGame.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "DungeonGenerator.h"
#include "DungeonCollision.h"
#include "TextRenderer.h"
#include "TextStyle.h"
#include "ConsumableFactory.h"
#include "FloorItemGenerator.h"

#ifdef _DEBUG
#include "imgui.h"
#include "Material.h"
#endif

namespace
{
    const char* TXT_BOSS = u8"ボスを倒すと階段が解放されます。";
    const char* TXT_UNLOCKED = u8"階段が解放されました。";
    const char* TXT_REST = u8"休憩エリア：帰還するか階段で先に進むか選択してください。";
	const char* TXT_LOCKED = u8"階段はまだ解放されていません。";
    const char* TXT_ADVANCE = u8"[決定]　先へ進む(力尽きるとアイテムを失います)";
	const char* TXT_RETURN = u8"[決定]　帰還する(アイテムを持ち帰れます)";

    MenuInput ReadMenuInput()
    {
        auto& input = InputManager::Instance();

        MenuInput result{};

        result.toggle = input.IsTrigger(InputAction::Pause);
        result.cancel = input.IsTrigger(InputAction::Cancel);
        result.decide = input.IsTrigger(InputAction::Decide);

        result.up = input.IsRepeat(InputAction::Up);
        result.down = input.IsRepeat(InputAction::Down);
        result.left = input.IsRepeat(InputAction::Left);
        result.right = input.IsRepeat(InputAction::Right);

        return result;
    }
}

DemoCamera::DemoCamera()
{
    m_pos = {0.0f, 8.0f, -10.0f};
    m_near = 0.1f;
    m_far = 100.0f;
}


SceneGame::SceneGame(const RunStartConfig& config, bool buildFirstFloor)
{
    // マップや床アイテムの生成に使う
    m_run.baseSeed = config.baseSeed;

    m_run.quests.questIDs = config.questIDs;
    m_run.normalEnemyKills = 0;

    // 応急回復薬を配布する前に受け取る
    m_run.inventory = config.initialInventory;

    const bool playerReady = m_player.Init(config.initialWeapon);
    if (!playerReady)
    {
        MessageBoxA(
            nullptr,
            "プレイヤーの初期化に失敗",
            "Error",
            MB_OK);
    }

    // この後は既存の初期化処理を残す

	m_enemyBullets.SetColor({ 1.0f, 0.6f, 0.1f, 1.0f });


    const bool menuReady = m_menuRenderer.Init();
    if (!menuReady)
    {
        MessageBoxA(
            nullptr,
            "メニュー描画の初期化に失敗",
            "Error",
            MB_OK
        );
	}

#ifdef _DEBUG
    //m_run.inventory.AddConsumable(
    //    ConsumableID::HealingPotion, 3);
#endif

    if (config.initialEmergencyPotionCount > 0)
    {
        const bool added =
            m_run.inventory.AddConsumable(
                ConsumableID::EmergencyHealingPotion,
                config.initialEmergencyPotionCount);

        if (!added)
        {
            MessageBoxA(
                nullptr,
                "初期アイテムの追加に失敗",
                "Error",
                MB_OK);
        }
    }

    m_initialized = playerReady && menuReady;
    if (buildFirstFloor) StartFloor(1);
}

SceneGame::~SceneGame()
{
	InputManager::Instance().SetGamePlayMouseMode(false);
}

void SceneGame::Update()
{
	const float dt = 1.0f / fFPS;

    auto& input = InputManager::Instance();


	// メニューの更新処理
    if (m_player.GetHealth().IsDead())
    {
        // 死亡時はメニューを開かない
        m_menu.Close();
        input.SetGamePlayMouseMode(false);
        m_playerInput.Reset();

        m_weaponStatusWindow.Close();

	}
    else if (m_menuRenderer.IsReady())
    {
        const MenuInput menuInput = ReadMenuInput();


        StatusDisplayInfo statusInfo{};

        statusInfo.itemCount =
            m_run.inventory.GetTotalItemCount();
        statusInfo.itemCapacity =
            m_run.inventory.GetCapacity();
        statusInfo.money =
            SceneManager::Instance()
            .GetGameSession()
            .GetMoney();

        const bool menuHandled = m_menu.Update(
            menuInput,
            m_run.inventory,
            m_player.GetEquipmentWeapon(),
            statusInfo);

        // returnする前に、操作依頼を処理する
        if (const auto request = m_menu.ConsumeItemAction())
        {
            auto& inventory = m_run.inventory;

            if (request->action == ItemAction::Discard)
			{   // 捨てる場合は、持ち物から減らす
                if (const auto* material =
                    std::get_if<MaterialID>(&request->item))
                {
                    inventory.RemoveMaterial(*material, 1);
                }
                else if (const auto* consumable =
                    std::get_if<ConsumableID>(&request->item))
                {
                    inventory.RemoveConsumable(*consumable, 1);
                }
            }
            else if (request->action == ItemAction::Use)
			{   // 使う場合は、消耗品を使用する
                const auto* id =
                    std::get_if<ConsumableID>(&request->item);

                if (id && inventory.GetConsumableCount(*id) > 0)
                {
                    auto item = ConsumableFactory::Create(*id);

                    if (item)
                    {
                        ConsumableUseContext context{
                            m_player.GetHealth()
                        };

                        if (item->Use(context))
                        {
                            inventory.RemoveConsumable(*id, 1);
                        }
                    }
                }
            }

            // 使用・破棄の結果を持ち物一覧に反映する
            m_menu.FinishItemAction(inventory);

            // メニュー中はゲーム更新が止まるため、
            // HP表示もここで更新する
            m_hud.Update(
                0.0f,
                m_player.GetHealth(),
                m_run.floor);
        }

        if (m_menu.ConsumeSuspendRequest())
        {
            SceneManager::Instance().SuspendGame(*this);
            return;
        }

        if (menuHandled)
        {
            m_weaponStatusWindow.Close();

            input.SetGamePlayMouseMode(false);
            m_playerInput.Reset();

            return;
        }
    }


    // タイトルに戻る処理
    //if (input.IsTrigger(InputAction::Cancel)) {
    //    SceneManager::Instance().RequestChange(SceneType::Title);
    //    return;
    //}

    // 死亡後、操作を止めて、少し待ってからシーンを切り替える
    if (m_player.GetHealth().IsDead())
    {
        constexpr float GAMEOVER_DELAY = 1.0f;

        m_deadTimer += dt;
        m_playerBullets.Update(dt);
        m_hud.Update(dt, m_player.GetHealth(),
            m_run.floor);
		m_hud.UpdateBossHealth(dt, m_enemies.GetBossHealthInfo());

        if (m_deadTimer >= GAMEOVER_DELAY)
        {
            SceneManager::Instance().SetRunResult(m_run.MakeResult(RunEnd::Died));
            SceneManager::Instance().RequestChange(SceneType::GameOver);
        }

        return;
    }

#ifdef _DEBUG
    if (input.IsTrigger(InputAction::Reset))
    {
        m_player.SetPosition(m_floorWorld.GetStartPosition());
    }
#endif

	// ゲームプレイ中は、マウスカーソルを非表示にして、照準操作を有効にする
    input.SetGamePlayMouseMode(true);

    // プレイヤーの更新処理
    m_player.Update(dt);

    // 壁の外に押し出す
    m_player.SetPosition(
        DungeonCollision::PushOutCircle(
            m_floorWorld.GetMap(), m_player.GetTransform().GetPos(), m_player.GetRadius()));

    m_camera.SetTargetPos(
        m_player.GetTransform().GetPos());

#ifdef _DEBUG
	m_wallTest.Update(m_camera);
	m_dungeonView.Update();
#endif

	// カメラの更新処理
    m_camera.Update();


	// プレイヤーの照準更新
    m_playerInput.Update(
        input.GetAimSample(),
        m_camera,
        m_player.GetTransform().GetPos(),
        dt);

    if (m_playerInput.IsValid())
    {
        m_player.UpdateAim(
            m_playerInput.GetTarget());
    }

    m_player.UpdateFire(dt);

    // 敵の更新
    m_enemies.Update(
        dt,
        m_player.GetTransform().GetPos(),
        m_floorWorld.GetMap());


    // プレイヤーの発射依頼を管理クラスにわたす
    for (const auto& shot : m_player.TakeShots())
    {
        m_playerBullets.Spawn(shot);
	}

	// 敵の発射依頼を管理クラスにわたす
    for (const auto& shot : m_enemies.ConsumeShots())
    {
        m_enemyBullets.Spawn(shot);
    }

    // 生成された弾の更新
	m_playerBullets.Update(dt);
	m_enemyBullets.Update(dt);


    // 戦闘処理
    const CombatResult combatResult =
        m_combat.Resolve(
            m_player,
            m_floorWorld.GetMap(),
            m_enemies.GetEnemies(),
            m_playerBullets.GetBullets(),
            m_enemyBullets.GetBullets());

    for (std::size_t i = 0;
        i < m_run.quests.kills.size();
        ++i)
    {
        m_run.quests.kills[i] +=
            combatResult.defeatedByType[i];
    }

	// プレイヤーがダメージを受けた場合、HUDに通知する
    if (combatResult.playerDamaged)
    {
        m_hud.OnPlayerHit();
    }

    // ドロップアイテムの更新
    m_drops.Spawn(m_enemies.ConsumeDrops());
    m_drops.Update(
        dt,
        m_player.GetTransform().GetPos(),
        m_player.GetRadius(),
        m_run.inventory);

    if (!m_player.GetHealth().IsDead() &&
        m_menuRenderer.IsReady())
    {
        const auto playerPos =
            m_player.GetTransform().GetPos();

        const float playerRadius =
            m_player.GetRadius();

        auto nearby = m_drops.FindNearbyWeapon(
            playerPos,
            playerRadius);

        if (nearby &&
            input.IsTrigger(InputAction::Interact))
        {
            WeaponInstance nextWeapon =
                m_player.GetEquipmentWeapon();

            // 表示対象のIDを指定して交換する
            const bool exchanged =
                m_drops.ExchangeWeapon(
                    nearby->id,
                    playerPos,
                    playerRadius,
                    nextWeapon);

            if (exchanged)
            {
                m_player.EquipWeapon(nextWeapon);

                // 床と装備が入れ替わったので、
                // 表示内容も取り直す
                nearby = m_drops.FindNearbyWeapon(
                    playerPos,
                    playerRadius);
            }
        }

        if (nearby)
        {
            // 毎フレーム、現在の装備と床の武器を表示する
            m_weaponStatusWindow.OpenComparison(
                m_player.GetEquipmentWeapon(),
                nearby->weapon);
        }
        else
        {
            m_weaponStatusWindow.Close();
        }
    }
    else
    {
        m_weaponStatusWindow.Close();
    }

#ifdef _DEBUG
    if (input.IsTrigger(DebugKey::DamagePlayer)) m_player.GetHealth().TakeDamage(10.0f);
    if (input.IsTrigger(DebugKey::HealPlayer))   m_player.GetHealth().Heal(10.0f);
    if (input.IsTrigger(DebugKey::NextFloor))    StartFloor(m_run.floor + 1);

    // 持ち物の確認
    //ImGui::Begin("Inventory");
    //ImGui::Text("%s: %d", GetMaterialInfo(MaterialID::Jelly).name, m_run.inventory.GetMaterialCount(MaterialID::Jelly));
    //ImGui::End();

	// デバッグ用に、Bでボスを倒したことにする
    if (m_floorRule.unlockStairsOnBossDefeat &&
        input.IsKeyTrigger('B'))
        m_stairsUnlocked = true;

#endif

    if (m_floorRule.unlockStairsOnBossDefeat &&
        m_enemies.IsBossDefeated())
    {
        m_stairsUnlocked = true;
	}

    m_hud.Update(dt, m_player.GetHealth(),m_run.floor);



    CheckStairs();

	m_hud.UpdateBossHealth(dt, m_enemies.GetBossHealthInfo());
}

void SceneGame::Draw()
{
	m_floorWorld.Draw(m_camera, m_player.GetTransform().GetPos());

   // 地面の描画処理
   // m_ground.Draw(m_camera);

#ifdef _DEBUG
    // 壁の描画処理
	//m_wallTest.Draw(m_camera);
#endif


    // プレイヤーの描画処理
    m_player.Draw(m_camera);

    // 敵の描画処理
    m_enemies.Draw(m_camera);

    // ドロップアイテムの描画
    m_drops.Draw(m_camera);

	// 弾の描画処理
	m_playerBullets.Draw(m_camera);
	m_enemyBullets.Draw(m_camera);

#ifdef _DEBUG
    // デバッグ描画
    m_player.DrawDebug(m_camera);
#endif

    m_playerInput.Draw(
        m_camera,
        m_player.GetTransform().GetPos());

    m_hud.Draw();
	DrawGuideText();

	// メニューの描画処理
	m_menu.Draw(m_menuRenderer);

	// 武器取得ウィンドウの描画処理
    m_weaponStatusWindow.Draw(m_menuRenderer);
}

void SceneGame::StartFloor(int floor)
{
    m_run.floor = floor;

	const FloorType type =
        RunState::GetFloorType(floor);

	EnterArea(MakeFloorRule(type));
}

void SceneGame::StartRestFloor()
{
	// 階層番号を増やさずに、休憩階層を開始する
	EnterArea(MakeFloorRule(FloorType::Rest));
}

void SceneGame::EnterArea(const FloorRule& rule)
{
	// 武器取得ウィンドウを閉じる
    m_weaponStatusWindow.Close();

    m_playerInput.Reset();
	m_menu.Close();

    m_floorRule = rule;

	m_stairsUnlocked =
        !rule.unlockStairsOnBossDefeat;

	m_guidePrompt = GuidePrompt::None;

    // 現在の階層番号から生成用シードを取得
	const unsigned int seed =
        m_run.GetSeed(m_run.floor);

    // 前エリアに存在するオブジェクトをクリア
	m_player.ClearShotRequests();

	m_playerBullets.Clear();
	m_enemyBullets.Clear();
	m_enemies.Clear();
	m_drops.Clear();

	// 新しい階層を生成
	m_floorWorld.Build(m_floorRule, seed);

	// プレイヤーをスタート位置に移動
	m_player.SetPosition(m_floorWorld.GetStartPosition());

	const auto& map = m_floorWorld.GetMap();

	// フロアアイテムの生成
    std::vector<DirectX::XMFLOAT3> blockedPositions;

    // 帰還ゲートの周囲を避ける
    if (m_floorRule.canReturn)
    {
        blockedPositions.push_back(
            m_floorWorld.GetReturnGatePosition());
    }

    // ボスの初期位置の周囲を避ける
    if (m_floorRule.spawnBoss)
    {
        blockedPositions.push_back(
            m_floorWorld.GetBossSpawnPosition());
    }

    std::vector<DropRequest> floorItems;

    const bool generated =
        FloorItemGenerator::Generate(
            map,
            m_floorRule,
            seed,
            blockedPositions,
            floorItems);

    if (!generated)
    {
        MessageBoxA(
            nullptr,
            "床アイテムを指定数配置できませんでした。",
            "Error",
            MB_OK);

        SceneManager::Instance().RequestChange(
            SceneType::Title);

        return;
    }

	// 生成された床アイテムをドロップマネージャに渡す
    m_drops.Spawn(floorItems);

    // 通常敵の生成
    if (m_floorRule.spawnNormalEnemies)
    {
        m_enemies.SpawnForFloor(map, m_run.floor,seed);
	}

    // ボスの生成
    if (m_floorRule.spawnBoss)
    {
        m_enemies.SpawnBoss(
            m_floorWorld.GetBossSpawnPosition());
	}

	// 前のボスのゲージ状態をリセットする
	m_hud.ResetBossHealth();

    // 新しいエリアの状態を反映させる
	m_hud.UpdateBossHealth(0.0f, m_enemies.GetBossHealthInfo());

    // カメラの配置
	m_camera.SetTargetPos(
        m_player.GetTransform().GetPos());

	m_camera.Update();
}

void SceneGame::CheckStairs()
{
    m_guidePrompt = GuidePrompt::None;

    const auto playerPos = m_player.GetTransform().GetPos();

    auto& input = InputManager::Instance();

    // 帰還ゲート
    if (m_floorRule.canReturn &&
        m_floorWorld.IsOnReturnGate(playerPos))
    {
        m_guidePrompt = GuidePrompt::Return;

        if (input.IsTrigger(InputAction::Decide))
        {
            SceneManager::Instance().SetRunResult(
                m_run.MakeResult(RunEnd::Returned));

            SceneManager::Instance().RequestChange(
                SceneType::Result);
        }

        return;
    }

    // 階段の上にいなければ何もしない
    if (!m_floorWorld.IsOnStairs(playerPos))
    {
        return;
    }

    // ロック中
    if (!m_stairsUnlocked)
    {
        m_guidePrompt = GuidePrompt::Locked;
        return;
    }

    // 確認が必要なエリアでは決定入力を待つ
    if (m_floorRule.requiredAdvanceConfirm)
    {
        m_guidePrompt = GuidePrompt::Advance;

        if (!input.IsTrigger(InputAction::Decide))
        {
            return;
        }
    }

    // 休憩エリアから次の階層へ
    if (m_floorRule.type == FloorType::Rest)
    {
        StartFloor(m_run.floor + 1);
        return;
    }

    // 最終階からはクリアへ
    if (m_run.IsLastFloor())
    {
        SceneManager::Instance().SetRunResult(
            m_run.MakeResult(RunEnd::Cleared));

        SceneManager::Instance().RequestChange(
            SceneType::Result);

        return;
    }

    // ボス階からは休憩エリアへ
    if (m_floorRule.type == FloorType::Boss)
    {
        StartRestFloor();
        return;
    }

    // 通常階からは次の階層へ
    StartFloor(m_run.floor + 1);
}

void SceneGame::DrawGuideText()
{
    TextRenderer& text = TextRenderer::Instance();
    const float cx = static_cast<float>(SCREEN_WIDTH) * 0.5f;
    const float screenH = static_cast<float>(SCREEN_HEIGHT);

    const int prevSize = text.GetFontSize();
    text.SetFontSize(22);
    text.SetCharacterSpacing(0.0f);
    text.SetLineSpacing(0.0f);
    text.SetMaxWidth(0.0f);

    TextStyle style;
    style.enableShadow = true;
    style.align = TextAlign::Center;

    // 画面上部：階層の案内
    const char* top = nullptr;
    if (m_floorRule.type == FloorType::Boss) top = m_stairsUnlocked ? TXT_UNLOCKED : TXT_BOSS;
    else if (m_floorRule.type == FloorType::Rest) top = TXT_REST;
    if (top) text.DrawString(top, cx, 24.0f, style);

    // 画面下部：ゲートや階段の上に立っているときの操作案内
    const char* bottom = nullptr;
    if (m_guidePrompt == GuidePrompt::Locked)  bottom = TXT_LOCKED;
    if (m_guidePrompt == GuidePrompt::Advance) bottom = TXT_ADVANCE;
    if (m_guidePrompt == GuidePrompt::Return)  bottom = TXT_RETURN;
    if (bottom)
    {
        style.color = DirectX::XMFLOAT4(1.0f, 0.9f, 0.3f, 1.0f);
        text.DrawString(bottom, cx, screenH - 90.0f, style);
    }

    text.SetFontSize(prevSize);
}
