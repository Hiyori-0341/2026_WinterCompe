#include "SceneGame.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "Collision.h"
#include "DungeonGenerator.h"
#include "DungeonCollision.h"

#ifdef _DEBUG
#include "imgui.h"
#include "Material.h"
#endif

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
        m_player.SetPosition(DungeonMap::TileToWorld(m_map.startX, m_map.startY));
    }

    // 壁の外に押し出す
    m_player.SetPosition(
        DungeonCollision::PushOutCircle(
            m_map, m_player.GetTransform().GetPos(), m_player.GetRadius()));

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
        m_map);

	// 弾の当たり判定
	CheckBulletWallHits();
    m_enemies.HitBullets(m_bullets);
	CheckBulletHits();

    // ドロップアイテムの
    m_drops.Spawn(m_enemies.ConsumeDrops());
    m_drops.Update(dt, m_player.GetTransform().GetPos(), m_player.GetRadius(), m_run.inventory);

    // 敵とプレイヤーの接触判定
    m_enemies.ApplyContactDamage(
        m_player.GetTransform().GetPos(),
        m_player.GetRadius(),
        m_player.GetHealth());

#ifdef _DEBUG
    if (input.IsTrigger(DebugKey::DamagePlayer)) m_player.GetHealth().TakeDamage(10.0f);
    if (input.IsTrigger(DebugKey::HealPlayer))   m_player.GetHealth().Heal(10.0f);
    if (input.IsTrigger(DebugKey::NextFloor))    StartFloor(m_run.floor + 1);

    // 持ち物の確認
    ImGui::Begin("Inventory");
    ImGui::Text("%s: %d", GetMaterialInfo(MaterialID::Jelly).name, m_run.inventory.GetMaterialCount(MaterialID::Jelly));
    ImGui::End();
#endif

    m_hud.Update(dt, m_player.GetHealth(),m_run.floor,m_run.inventory.GetMaterialCount(MaterialID::Jelly));

    CheckStairs();
}

void SceneGame::Draw()
{
    m_dungeonRenderer.Draw(
        m_camera,
        m_map,
        m_player.GetTransform().GetPos());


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
}

void SceneGame::CheckBulletHits()
{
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

        if(DungeonCollision::IsWallAt(m_map, bullet.GetPos()))
        {
            bullet.Kill();
		}
    }

}

void SceneGame::StartFloor(int floor)
{
    m_run.floor = floor;

    // ダンジョンの生成
    DungeonParams params;
    m_map = DungeonGenerator::Generate(params, m_run.GetSeed(floor));

    // 生成された開始タイルにプレイヤーを配置する
    const auto startPos =
        DungeonMap::TileToWorld(m_map.startX, m_map.startY);

    m_player.SetPosition(startPos);

    // 飛んでいる弾を消去する
    m_bullets.Clear();

    // 前の階層の敵を消し、新しい階層の敵を生成
    m_enemies.Clear();
    m_enemies.SpawnForFloor(m_map, floor, m_run.GetSeed(floor));

    // 標的の初期位置を設定する
    const Room& room = m_map.rooms[1];
    const DirectX::XMFLOAT3 pos = DungeonMap::TileToWorld(room.CenterX(), room.CenterY());
    m_target.SetPos({ pos.x,0.5f,pos.z });

    // カメラをプレイヤーの位置に合わせる
    m_camera.SetTargetPos(
        m_player.GetTransform().GetPos());
    m_camera.Update();

    // 
    m_drops.Clear();
}

void SceneGame::CheckStairs()
{
    // プレイヤー座標を求める
	const auto playerPos = m_player.GetTransform().GetPos();
    int tileX, tileY;
    DungeonMap::WorldToTile(playerPos, tileX, tileY);

    // タイルが階段でなければreturn
   if(tileX != m_map.stairsX || tileY != m_map.stairsY)     return;

   // 最終階層を攻略したらリザルトへ
   if (m_run.IsLastFloor())
   {
       SceneManager::Instance().SetRunResult(m_run.MakeResult(RunEnd::Cleared));
       SceneManager::Instance().RequestChange(SceneType::Result);
       return;
   }

    StartFloor(m_run.floor + 1);
}
