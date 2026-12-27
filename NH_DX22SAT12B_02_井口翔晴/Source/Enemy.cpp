#include "Enemy.h"
#include "Camera.h"
#include "DungeonMap.h"
#include "DungeonCollision.h"
#include "Geometory.h"
#include "DirectX.h"
#include "Player.h"

Enemy::Enemy(const DirectX::XMFLOAT3& pos, const EnemyData& data)
	: m_pos(pos)
	, m_radius(data.radius)
	, m_health(data.maxHealth)
	, m_contactDamage(data.contactDamage)
	, m_attackInterval(data.attackInterval)
	, m_attackTimer(0.0f)
	, m_dropMaterial(data.dropMaterial)
	, m_dropRate(data.dropRate)
	, m_color({ 1.0f, 0.2f, 0.2f, 1.0f })
{
}

void Enemy::Update(const EnemyContext& ctx)
{
	// 攻撃タイマーを、ctx.deltaTime 分減らす(0より小さくしない)
	m_attackTimer -= ctx.deltaTime;
	if (m_attackTimer < 0.0f) m_attackTimer = 0.0f;

	// 敵ごとの動作
	UpdateAI(ctx);

	// 壁からの押し出し
	m_pos = DungeonCollision::PushOutCircle(ctx.map, m_pos, m_radius);
}



void Enemy::Draw(const Camera& camera) const
{
	if (!IsAlive())	return;

	DirectX::XMFLOAT4X4 world;
	DirectX::XMStoreFloat4x4(
		&world,
		DirectX::XMMatrixTranspose(
			DirectX::XMMatrixScaling(m_radius * 2.0f, m_radius * 2.0f, m_radius * 2.0f) *
			DirectX::XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z)));

	Geometory::SetView(camera.GetViewMatrix());
	Geometory::SetProjection(camera.GetProjectionMatrix());

	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);

	Geometory::SetWorld(world);
	Geometory::DrawSphere(m_color);
}

void Enemy::TakeDamage(float damage)
{
	m_health.TakeDamage(damage);
}

bool Enemy::IsAlive()const
{
	return !m_health.IsDead();
}

const DirectX::XMFLOAT3& Enemy::GetPos() const
{
	return m_pos;
}

float Enemy::GetRadius() const
{
	return m_radius;
}

bool Enemy::CanAttack() const
{
	return m_attackTimer <= 0.0f;
}

void Enemy::OnAttacked()
{
	m_attackTimer = m_attackInterval;
}

float Enemy::GetContactDamage() const
{
	return m_contactDamage;
}

MaterialID Enemy::GetDropMaterial() const
{
	return m_dropMaterial;
}

float Enemy::GetDropRate() const
{
	return m_dropRate;
}

const Health& Enemy::GetHealth() const
{
	return m_health;
}

std::vector<ShotRequest> Enemy::TakeShots()
{
	std::vector<ShotRequest> shots;
	m_pendingShots.swap(shots);
	return shots;
}

void Enemy::RequestShot(const ShotRequest& shot)
{
	m_pendingShots.push_back(shot);
}
