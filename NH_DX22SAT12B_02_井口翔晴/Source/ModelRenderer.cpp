#include "ModelRenderer.h"
#include "Transform.h"
#include "Camera.h"
#include "ShaderList.h"

bool ModelRenderer::Load(
	const char* path, 
	float loadScale,
	Model::Flip flip)
{
	if (!path || !*path) return false;

	// 読み込みに失敗しても、既存のモデルを保持する
	auto model = std::make_unique<Model>();

	if(!model->Load(path, loadScale, flip))	return false;

	model->SetVertexShader(ShaderList::GetVS(ShaderList::VS_WORLD));
	model->SetPixelShader(ShaderList::GetPS(ShaderList::PS_LAMBERT));

	m_model = std::move(model);

	return true;
}

void ModelRenderer::Draw(
	const Transform& transform,
	const Camera& camera)
{
	if (!m_model) return;
	
	// ワールド行列、ビュー行列、射影行列を設定
	DirectX::XMFLOAT4X4 matricies[3];

	// Transformは転置前の行列を返す
	DirectX::XMStoreFloat4x4(
		&matricies[0],
		DirectX::XMMatrixTranspose(transform.GetWorldMatrix()));

	matricies[1] = camera.GetViewMatrix(true);
	matricies[2] = camera.GetProjectionMatrix(true);

	ShaderList::SetWVP(matricies);

	SetDepthTest(true);
	SetBlendMode(BLEND_NONE);
	SetCullingMode(D3D11_CULL_BACK);
	SetSamplerState(SAMPLER_LINEAR);

	// メッシュごとに対応するマテリアルの設定
	for (unsigned int i = 0; i < m_model->GetMeshNum(); ++i)
	{
		const auto* mesh = m_model->GetMesh(i);
		if (!mesh) continue;

		const auto* material = m_model->GetMaterial(mesh->materialID);
		if (!material) continue;

		ShaderList::SetMaterial(*material);

		m_model->Draw(static_cast<int>(i));

	}

}

bool ModelRenderer::IsLoaded() const
{
	return m_model != nullptr;
}