#pragma once
#include "Transform.h"
#include "ModelRenderer.h"

class Camera;

class Player
{
public:
	Player();
	~Player();

	bool Init();
	void Update(float deltaTime);
	void UpdateAim(const Camera& camera);

	void Draw(const Camera& camera);

	const Transform& GetTransform() const;

private:
	Transform m_transform;
	ModelRenderer m_renderer;

	float m_moveSpeed;
};