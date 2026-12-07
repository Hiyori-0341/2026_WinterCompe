#include "Model.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <memory>
#include <filesystem>


bool Model::MakeMesh(const void* ptr, float scale, Flip flip)
{
	// 事前準備
	aiVector3D zero3(0.0f, 0.0f, 0.0f);
	aiColor4D one4(1.0f, 1.0f, 1.0f, 1.0f);
	const aiScene* pScene = reinterpret_cast<const aiScene*>(ptr);
	float xFlip = flip == Flip::XFlip ? -1.0f : 1.0f;
	float zFlip = (flip == Flip::ZFlip || flip == Flip::ZFlipUseAnime) ? -1.0f : 1.0f;
	int idx1 = (flip == Flip::XFlip || flip == Flip::ZFlip || flip == Flip::ZFlipUseAnime) ? 2 : 1;
	int idx2 = (flip == Flip::XFlip || flip == Flip::ZFlip || flip == Flip::ZFlipUseAnime) ? 1 : 2;

	// メッシュの作成
	if (!pScene || !pScene->HasMeshes()) return false;
    m_meshes.resize(pScene->mNumMeshes);
	for (unsigned int i = 0; i < m_meshes.size(); ++i)
	{
		// 頂点書き込み先の領域を用意
		m_meshes[i].vertices.resize(pScene->mMeshes[i]->mNumVertices);

		// 頂点データの書き込み
		for (unsigned int j = 0; j < m_meshes[i].vertices.size(); ++j) {

			//モデルデータから値の取得
			//座標の取得
			aiVector3D pos = pScene->mMeshes[i]->mVertices[j];
			//法線の取得
			aiVector3D normal = pScene->mMeshes[i]->HasNormals()?
				pScene->mMeshes[i]->mNormals[j] : zero3;
			//テクスチャ座標の取得
			aiVector3D uv = pScene->mMeshes[i]->HasTextureCoords(0) ?
				pScene->mMeshes[i]->mTextureCoords[0][j] : zero3;
			//色情報の取得
			aiColor4D color = pScene->mMeshes[i]->HasVertexColors(0) ?
				pScene->mMeshes[i]->mColors[0][j] : one4;

			//値を設定
			m_meshes[i].vertices[j] =
			{
				DirectX::XMFLOAT3(pos.x * scale * xFlip, pos.y * scale, pos.z * scale * zFlip),
				DirectX::XMFLOAT3(normal.x * xFlip, normal.y, normal.z * zFlip),
				DirectX::XMFLOAT2(uv.x, uv.y),
				DirectX::XMFLOAT4(color.r,color.g,color.b,color.a)
			};
		}

		// ボーン生成
		MakeWeight(pScene, i);

		// インデックスの書き込み先の用意
		// mNumFacesはポリゴンの数を表す(１ポリゴンで3インデックス
		m_meshes[i].indices.resize(pScene->mMeshes[i]->mNumFaces * 3);

		// インデックスの書き込み
		for (unsigned int j = 0; j < pScene->mMeshes[i]->mNumFaces; ++j) {
			
			//モデルデータから値の取得
			const aiFace& face = pScene->mMeshes[i]->mFaces[j];	//Faceはポリゴンデータを表す構造体

			// ポリゴンが三角形でない場合はエラー
			if(face.mNumIndices != 3 || face.mIndices == nullptr)
				return false;

			for (unsigned int k = 0; k < 3; ++k)
                if (face.mIndices[k] >= m_meshes[i].vertices.size()) return false;
            const size_t idx = static_cast<size_t>(j) * 3;

			//値の設定
			m_meshes[i].indices[idx + 0] = face.mIndices[0];
			m_meshes[i].indices[idx + 1] = face.mIndices[idx1];
			m_meshes[i].indices[idx + 2] = face.mIndices[idx2];
		}

		// マテリアルの割り当て
		m_meshes[i].materialID = pScene->mMeshes[i]->mMaterialIndex;
		
		
		//頂点バッファ作成に必要なデータを設定
		// D3D11 buffer counts must fit in UINT before narrowing from size_t.
		const auto maxBufferCount = (std::numeric_limits<UINT>::max)();
		if (m_meshes[i].vertices.empty() || m_meshes[i].indices.empty() ||
            m_meshes[i].vertices.size() > maxBufferCount / sizeof(Vertex) ||
			m_meshes[i].indices.size() > maxBufferCount / sizeof(unsigned long))
		{
			return false;
		}

		MeshBuffer::Description desc = {};
		desc.pVtx     = m_meshes[i].vertices.data();
		desc.vtxSize  = sizeof(Vertex);
		desc.vtxCount = static_cast<UINT>(m_meshes[i].vertices.size());
		desc.pIdx     = m_meshes[i].indices.data();
		desc.idxSize  = sizeof(unsigned long);
		desc.idxCount = static_cast<UINT>(m_meshes[i].indices.size());
		desc.topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

		//頂点バッファ作成
		m_meshes[i].pMesh = new MeshBuffer;
		if (FAILED(m_meshes[i].pMesh->Create(desc))) return false;

	}
    return true;
}
void Model::MakeMaterial(const void* ptr, std::string directory)
{
	// 事前準備
	aiColor3D color(0.0f, 0.0f, 0.0f);
	float shininess = 0.0f;
	const aiScene* pScene = reinterpret_cast<const aiScene*>(ptr);

	// マテリアルの作成
	m_materials.resize(pScene->mNumMaterials);
	for (unsigned int i = 0; i < m_materials.size(); ++i)
	{
		// ☆各種マテリアルパラメーターの読み取り


		// テクスチャ読み込み処理
		auto& output = m_materials[i];
        output.diffuse = {1.0f, 1.0f, 1.0f, 1.0f};
        output.ambient = {0.3f, 0.3f, 0.3f, 1.0f};
        output.specular = {0.0f, 0.0f, 0.0f, 0.0f};
        const aiMaterial* source = pScene->mMaterials[i];
        if (source->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS)
            output.diffuse = {color.r, color.g, color.b, 1.0f};
        if (source->Get(AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS)
            output.specular = {color.r, color.g, color.b, 0.0f};
        if (source->Get(AI_MATKEY_SHININESS, shininess) == AI_SUCCESS)
            output.specular.w = shininess;
        HRESULT hr;
		aiString path;

		// テクスチャのパス情報を読み込み
		m_materials[i].pTexture = nullptr;
		if (pScene->mMaterials[i]->Get(AI_MATKEY_TEXTURE_DIFFUSE(0), path) != AI_SUCCESS) {
			continue;
		}

		// テクスチャ領域確保
		m_materials[i].pTexture = new Texture;

		// そのまま読み込み
		hr = m_materials[i].pTexture->Create(path.C_Str());
		if (SUCCEEDED(hr)) { continue; }

		// ディレクトリと連結して探索
		hr = m_materials[i].pTexture->Create((directory + path.C_Str()).c_str());
		if (SUCCEEDED(hr)) { continue; }

		// モデルと同じ階層を探索
		// パスからファイル名のみ取得
		std::string fullPath = path.C_Str();
		std::string::iterator strIt = fullPath.begin();
		while (strIt != fullPath.end()) {
			if (*strIt == '/')
				*strIt = '\\';
			++strIt;
		}
		size_t find = fullPath.find_last_of("\\");
		std::string fileName = fullPath;
		if (find != std::string::npos)
			fileName = fileName.substr(find + 1);
		// テクスチャの読込
		hr = m_materials[i].pTexture->Create((directory + fileName).c_str());
		if (SUCCEEDED(hr)) { continue; }

		// テクスチャが見つからなかった
		delete m_materials[i].pTexture;
		m_materials[i].pTexture = nullptr;
#ifdef _DEBUG
		m_errorStr += path.C_Str();
#endif
	}
}