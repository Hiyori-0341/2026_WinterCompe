#include "SceneFade.h"
#include "Sprite.h"
#include "Defines.h"
#include <wrl/client.h>

SceneFade::SceneFade()
:m_animeFrame(0)
,m_maxFrame(1)
,m_isFadeOut(false)
,m_isActive(false)
{
	
}

SceneFade::~SceneFade()
{

}

bool SceneFade::Init()
{
    const char* code = R"(
        struct PS_IN
        {
            float4 pos   : SV_POSITION;
            float2 uv    : TEXCOORD0;
            float4 color : COLOR0;
        };

        float4 main(PS_IN pin) : SV_TARGET
        {
            return float4(0.0f, 0.0f, 0.0f, pin.color.a);
        }
    )";

    m_fadePS = std::make_unique<PixelShader>();

    if (FAILED(m_fadePS->Compile(code)))
    {
        m_fadePS.reset();
        return false;
    }

    return true;
}

void SceneFade::Uninit()
{
    m_isActive = false;
    m_fadePS.reset();
}

void SceneFade::Update()
{
	if (m_isActive && !IsFinish())
	{
		m_animeFrame++;
	}
}

void SceneFade::Draw()
{
    if (!m_isActive || !m_fadePS)
        return;

    // 不透明度を計算
    float alpha =
        static_cast<float>(m_animeFrame) / m_maxFrame;

    // フェードインの場合は反転
    if (!m_isFadeOut)
        alpha = 1.0f - alpha;

    if (alpha <= 0.0f)
        return;

    // 現在の描画設定を保存
    auto* context = GetContext();

    Microsoft::WRL::ComPtr<ID3D11DepthStencilState> depth;
    Microsoft::WRL::ComPtr<ID3D11BlendState> blend;
    Microsoft::WRL::ComPtr<ID3D11RasterizerState> raster;

    UINT stencilRef = 0;
    UINT sampleMask = 0;
    float blendFactor[4] = {};

    context->OMGetDepthStencilState(
        depth.GetAddressOf(), &stencilRef);

    context->OMGetBlendState(
        blend.GetAddressOf(), blendFactor, &sampleMask);

    context->RSGetState(raster.GetAddressOf());

    // 深度判定を無効にする
    SetDepthTest(false);

    // 半透明描画を有効にする
    SetBlendMode(BLEND_ALPHA);

    SetCullingMode(D3D11_CULL_NONE);

    // 単位行列の作成
    DirectX::XMFLOAT4X4 identity;

    DirectX::XMStoreFloat4x4(
        &identity,
        DirectX::XMMatrixIdentity()
    );

    // シェーダーを設定
    Sprite::SetVertexShader(nullptr);
    Sprite::SetPixelShader(m_fadePS.get());

    // カメラの影響を受けないようにする
    Sprite::SetWorld(identity);
    Sprite::SetView(identity);
    Sprite::SetProjection(identity);

    // 画面全体に描画
    Sprite::SetOffset({ 0.0f, 0.0f });
    Sprite::SetSize({ 2.0f, 2.0f });

    Sprite::SetUVPos({ 0.0f, 0.0f });
    Sprite::SetUVScale({ 1.0f, 1.0f });

    // テクスチャを使用しない
    Sprite::SetTexture(nullptr);

    // 黒色と不透明度を設定
    Sprite::SetColor({ 0.0f, 0.0f, 0.0f, alpha });

    // 実際に描画する
    Sprite::Draw();

    // シェーダーと色を元に戻す
    Sprite::SetPixelShader(nullptr);
    Sprite::SetColor({ 1.0f, 1.0f, 1.0f, 1.0f });

    // 描画設定を復元
    context->OMSetDepthStencilState(
        depth.Get(), stencilRef);

    context->OMSetBlendState(
        blend.Get(), blendFactor, sampleMask);

    context->RSSetState(raster.Get());
}

void SceneFade::Start(float time, bool isOut)
{
	m_animeFrame = 0;
	m_maxFrame = static_cast<int>(time * fFPS + 0.5f);

	if (m_maxFrame < 1)
		m_maxFrame = 1;

	m_isFadeOut = isOut;
	m_isActive = true;
}

bool SceneFade::IsFinish()
{
	return !m_isActive || m_animeFrame >= m_maxFrame;
}

bool SceneFade::IsFadeOut()
{
    return m_isFadeOut;
}
