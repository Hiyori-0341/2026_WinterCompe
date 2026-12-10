#include <DirectXMath.h>
#include "UIBase.h"
#include "Sprite.h"
#include "Texture.h"
#include "Defines.h"

void UIBase::Show()
{
	m_isVisible = true;
}

void UIBase::Hide()
{
	m_isVisible = false;
}

void UIBase::DrawSprite(Texture& tex, DirectX::XMFLOAT2 pos, DirectX::XMFLOAT2 size, float alpha)
{
    DrawSprite(tex, pos, size, DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, alpha));
}

void UIBase::DrawSprite(Texture& tex, DirectX::XMFLOAT2 pos, DirectX::XMFLOAT2 size, const DirectX::XMFLOAT4& color)
{
    if (!IsVisible() || !tex.GetResource()) return;


    // 画面中央が原点。単位はpx、右・上が正
    DirectX::XMFLOAT4X4 identity;
    DirectX::XMStoreFloat4x4(
        &identity, DirectX::XMMatrixIdentity());

    DirectX::XMFLOAT4X4 world;
    DirectX::XMStoreFloat4x4(
        &world,
        DirectX::XMMatrixTranspose(
            DirectX::XMMatrixTranslation(
                2.0f * pos.x / SCREEN_WIDTH,
                2.0f * pos.y / SCREEN_HEIGHT,
                0.0f)));

    SetDepthTest(false);
    SetBlendMode(BLEND_ALPHA);
    SetCullingMode(D3D11_CULL_NONE);
    SetSamplerState(SAMPLER_LINEAR);

    Sprite::SetVertexShader(nullptr);
    Sprite::SetPixelShader(nullptr);

    Sprite::SetWorld(world);
    Sprite::SetView(identity);
    Sprite::SetProjection(identity);

    Sprite::SetOffset({ 0.0f, 0.0f });
    Sprite::SetSize({
        2.0f * size.x / SCREEN_WIDTH,
        2.0f * size.y / SCREEN_HEIGHT
        });

    Sprite::SetUVPos({ 0.0f, 0.0f });
    Sprite::SetUVScale({ 1.0f, 1.0f });
    Sprite::SetColor(color);

    Sprite::SetTexture(&tex);
    Sprite::Draw();
    Sprite::SetTexture(nullptr);
}

bool UIBase::IsVisible() const
{
	return m_isVisible;
}