#include "SceneGame.h"
#include "InputManager.h"

#include "SceneManager.h"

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

    m_camera.SetTargetPos(
        m_player.GetTransform().GetPos());

    m_camera.Update();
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

    // プレイヤーの更新処理
    m_player.Update(dt);

    m_camera.SetTargetPos(
        m_player.GetTransform().GetPos());

    m_camera.Update();

	// プレイヤーの照準更新
	m_player.UpdateAim(m_camera);
    m_player.UpdateFire(dt,m_bullets);
	m_bullets.Update(dt);



}

void SceneGame::Draw()
{
    // 地面の描画処理
    m_ground.Draw(m_camera);

    // プレイヤーの描画処理
    m_player.Draw(m_camera);

	// 弾の描画処理
	m_bullets.Draw(m_camera);

#ifdef _DEBUG
    // デバッグ描画
    m_player.DrawDebug(m_camera);
#endif

}
