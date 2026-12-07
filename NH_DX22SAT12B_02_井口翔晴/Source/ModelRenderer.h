#pragma once
#include <memory>
#include "Model.h"

class Transform;
class Camera;

class ModelRenderer
{
public:
	bool Load(const char* path,
		float loadScale = 1.0f,
		Model::Flip flip = Model::None);

	void Draw(
		const Transform& transform,
		const Camera& camera);

	bool IsLoaded() const;

private:
	std::unique_ptr<Model> m_model;
};