#include "Enemy.h"
#include "Camera.h"
#include "DungeonMap.h"
#include "DungeonCollision.h"
#include "Geometory.h"
#include "DirectX.h"

Enemy::Enemy(const DirectX::XMFLOAT3& pos, float radius, float maxHealth)
	: m_pos(pos)
	, m_radius(radius)
	, m_health(maxHealth)
	, m_contactDamage(5.0f)
	, m_attackInterval(1.0f)
	, m_attackTimer(0.0f)
	, m_dropMaterial(MaterialID::Jelly)
	, m_dropRate(1.0f)
{
}

void Enemy::Update(float deltaTime,
	const DirectX::XMFLOAT3& playerPos,
	const DungeonMap& map)
{
	// 攻撃タイマーをdeltaTime分減らす
	m_attackTimer -= deltaTime;
	// 0より小さくしない 
	if (m_attackTimer < 0)
	{
		m_attackTimer = 0.0f;
	}
	
	//UpdateAIで敵ごとの動作を呼ぶ
	UpdateAI(deltaTime, playerPos, map);

	//壁からの押し出し
	m_pos = DungeonCollision::PushOutCircle(map, m_pos, m_radius);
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
	Geometory::DrawSphere({1.0f, 0.2f, 0.2f, 1.0f});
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
