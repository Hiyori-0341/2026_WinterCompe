#include "SceneGame.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "Collision.h"
#include "DungeonGenerator.h"
#include "DungeonCollision.h"
#include "TextRenderer.h"
#include "TextStyle.h"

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
}

DemoCamera::DemoCamera()
{
    m_pos = {0.0f, 8.0f, -10.0f};
    m_near = 0.1f;
    m_far = 100.0f;
}

SceneGame::SceneGame()
{
    if (!m_player.Init())
    {
        MessageBoxA(
            nullptr,
            "プレイヤーモデルの読み込みに失敗",
            "Error",
            MB_OK
        );
    }

    StartFloor(1);
};

SceneGame::~SceneGame() = default;

void SceneGame::Update()
{
	const float dt = 1.0f / fFPS;

    auto& input = InputManager::Instance();

    // タイトルに戻る処理
    if (input.IsTrigger(InputAction::Cancel)) {
        SceneManager::Instance().RequestChange(SceneType::Title);
        return;
    }

    // 死亡後、操作を止めて、少し待ってからシーンを切り替える
    if (m_player.GetHealth().IsDead())
    {
        constexpr float GAMEOVER_DELAY = 1.0f;

        m_deadTimer += dt;
        m_bullets.Update(dt);
        m_hud.Update(dt, m_player.GetHealth(),
            m_run.floor, m_run.inventory.GetMaterialCount(MaterialID::Jelly));

        if (m_deadTimer >= GAMEOVER_DELAY)
        {
            SceneManager::Instance().SetRunResult(m_run.MakeResult(RunEnd::Died));
            SceneManager::Instance().RequestChange(SceneType::GameOver);
        }

        return;
    }

    // プレイヤーの更新処理
    m_player.Update(dt);

    if (input.IsTrigger(InputAction::Reset))
    {
        m_player.SetPosition(m_floorWorld.GetStartPosition());
    }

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

    m_camera.Update();

	// プレイヤーの照準更新
	m_player.UpdateAim(m_camera);
    m_player.UpdateFire(dt,m_bullets);
	m_bullets.Update(dt);

    // 敵の移動と攻撃タイマーの更新
    m_enemies.Update(
        dt,
        m_player.GetTransform().GetPos(),
        m_floorWorld.GetMap());

	// 弾の当たり判定
	CheckBulletWallHits();
    m_enemies.HitBullets(m_bullets);
	CheckBulletHits();

    // ドロップアイテムの更新
    m_drops.Spawn(m_enemies.ConsumeDrops());
    m_drops.Update(dt, m_player.GetTransform().GetPos(), m_player.GetRadius(), m_run.inventory);

    // 敵とプレイヤーの接触判定
    float damage = m_enemies.ApplyContactDamage(m_player.GetTransform().GetPos(), m_player.GetRadius(), m_player.IsInvincible());
    if (damage <= 0.0f)
    {
        damage = m_enemies.ApplyBulletDamage(m_player.GetTransform().GetPos(), m_player.GetRadius(), m_player.IsInvincible());
    }

    if (m_player.TakeDamage(damage)) m_hud.OnPlayerHit();

#ifdef _DEBUG
    if (input.IsTrigger(DebugKey::DamagePlayer)) m_player.GetHealth().TakeDamage(10.0f);
    if (input.IsTrigger(DebugKey::HealPlayer))   m_player.GetHealth().Heal(10.0f);
    if (input.IsTrigger(DebugKey::NextFloor))    StartFloor(m_run.floor + 1);

    // 持ち物の確認
    //ImGui::Begin("Inventory");
    //ImGui::Text("%s: %d", GetMaterialInfo(MaterialID::Jelly).name, m_run.inventory.GetMaterialCount(MaterialID::Jelly));
    //ImGui::End();
#endif

#ifdef _DEBUG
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

    m_hud.Update(dt, m_player.GetHealth(),m_run.floor,m_run.inventory.GetMaterialCount(MaterialID::Jelly));



    CheckStairs();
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

	// 標的の描画処理
	m_target.Draw(m_camera);

    // プレイヤーの描画処理
    m_player.Draw(m_camera);

    // 敵の描画処理
    m_enemies.Draw(m_camera);

    // ドロップアイテムの描画
    m_drops.Draw(m_camera);

	// 弾の描画処理
	m_bullets.Draw(m_camera);

#ifdef _DEBUG
    // デバッグ描画
    m_player.DrawDebug(m_camera);
#endif


    m_hud.Draw();
	DrawGuideText();
}

void SceneGame::CheckBulletHits()
{
	if (m_floorRule.type == FloorType::Rest) return;
	if (!m_target.IsAlive()) return;

    for (Bullet& bullets : m_bullets.GetBullets())
    {
		if (!bullets.IsAlive()) continue;

        // 弾の太さを標的の半径に足す
        const float hitRadius =
			m_target.GetRadius() + bullets.GetRadius();

        const bool hit = Collision::SegmentCircleXZ(
            bullets.GetPreviousPos(),
            bullets.GetPos(),
            m_target.GetPos(),
			hitRadius);

		if (!hit) continue;

        // 弾を消す
        bullets.Kill();
        // 標的にダメージを与える
        m_target.TakeDamage(1.0f);


        // 標的を倒した後は標的への判定を終了する
		if (!m_target.IsAlive()) break;
    }
}

void SceneGame::CheckBulletWallHits()
{
    for (auto& bullet : m_bullets.GetBullets())
    {
		if (!bullet.IsAlive()) continue;

        if(DungeonCollision::IsWallAt(m_floorWorld.GetMap(), bullet.GetPos()))
        {
            bullet.Kill();
		}
    }

}

void SceneGame::StartFloor(int floor)
{
    m_run.floor = floor;

	m_floorRule = MakeFloorRule(floor);
	m_stairsUnlocked =
        !m_floorRule.unlockStairsOnBossDefeat;

	m_guidePrompt = GuidePrompt::None;

    // ダンジョンの生成
	const unsigned int seed = m_run.GetSeed(floor);
	m_floorWorld.Build(m_floorRule, seed);

    // ダンジョン内のオブジェクトをクリア
    m_bullets.Clear();
	m_drops.Clear();
    m_enemies.Clear();

	m_player.SetPosition(
        m_floorWorld.GetStartPosition());

    // マップの取得
	const auto& map = m_floorWorld.GetMap();


    // 敵の生成
    if (m_floorRule.spawnNormalEnemies)
    {
		m_enemies.SpawnForFloor(map, floor, seed);
    }

    if (m_floorRule.spawnBoss)
    {
        m_enemies.SpawnBoss(map);
	}

    // Reset the temporary target; on rest floors it marks the return gate.
    m_target = Target{};
    auto targetPos = m_floorWorld.GetStartPosition();
    if (m_floorRule.canReturn)
    {
        targetPos = m_floorWorld.GetReturnGatePosition();
    }
    else if (map.rooms.size() >= 2)
    {
        const Room& room = map.rooms[1];
        targetPos = DungeonMap::TileToWorld(room.CenterX(), room.CenterY());
    }
    targetPos.y = 0.5f;
    m_target.SetPos(targetPos);

    // カメラをプレイヤーの位置に合わせる
    m_camera.SetTargetPos(
        m_player.GetTransform().GetPos());
    m_camera.Update();

}

void SceneGame::CheckStairs()
{
    m_guidePrompt = GuidePrompt::None;

    const auto playerPos = m_player.GetTransform().GetPos();

    auto& input = InputManager::Instance();

    // 帰還ゲート(休憩階層のみ)
    if (m_floorRule.canReturn &&
        m_floorWorld.IsOnReturnGate(playerPos))
    {
        m_guidePrompt = GuidePrompt::Return;
        if (input.IsTrigger(InputAction::Decide))
        {
            SceneManager::Instance().SetRunResult(m_run.MakeResult(RunEnd::Returned));
            SceneManager::Instance().RequestChange(SceneType::Result);
        }
        return;
    }

    // 階段
    if (!m_floorWorld.IsOnStairs(playerPos)) return;

    if (!m_stairsUnlocked)
    {
        m_guidePrompt = GuidePrompt::Locked;
        return;
    }

    // 最終階層を攻略したらリザルトへ
    if (m_run.IsLastFloor())
    {
        SceneManager::Instance().SetRunResult(m_run.MakeResult(RunEnd::Cleared));
        SceneManager::Instance().RequestChange(SceneType::Result);
        return;
    }

    // 休憩階層は、誤って乗っても進まないよう確認を入れる
    if (m_floorRule.requiredAdvanceConfirm)
    {
        m_guidePrompt = GuidePrompt::Advance;
        if (!input.IsTrigger(InputAction::Decide)) return;
    }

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
