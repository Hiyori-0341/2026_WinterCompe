#include "TextShader.h"

namespace
{
	const char* TEXT_VS =
		R"HLSL(
cbuffer Screen : register(b0)
{
	float2 screenSize;
	float2 padding;
};

struct VS_IN
{
	float2 pos : POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR0;
};

struct VS_OUT
{
	float4 pos : SV_POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR0;
};

VS_OUT main(VS_IN vin)
{
	VS_OUT vout;
	vout.pos = float4(
		vin.pos.x / screenSize.x * 2.0f - 1.0f,
		1.0f - vin.pos.y / screenSize.y * 2.0f,
		0.0f, 1.0f);
	vout.uv = vin.uv;
	vout.color = vin.color;
	return vout;
}
)HLSL";

	const char* TEXT_PS =
		R"HLSL(
Texture2D tex : register(t0);
SamplerState samp : register(s0);

struct PS_IN
{
	float4 pos : SV_POSITION;
	float2 uv : TEXCOORD0;
	float4 color : COLOR0;
};

float4 main(PS_IN pin) : SV_TARGET
{
	// アトラスはR8なので、文字の濃さはrに入っている
	float a = tex.Sample(samp,pin.uv).r;
	return float4(pin.color.rgb,pin.color.a * a);
}
)HLSL";
}

TextShader::TextShader()
	: m_pVS(nullptr)
	, m_pPS(nullptr)
{
}

TextShader::~TextShader()
{
	UnInit();
}

bool TextShader::Init()
{
	if(m_pVS && m_pPS)	return true;

	m_pVS = new VertexShader();
	if (FAILED(m_pVS->Compile(TEXT_VS)))
	{
		OutputDebugStringA("TextShader::Init() VertexShader Compile Failed\n");
		UnInit();
		return false;
	}

	m_pPS = new PixelShader();
	if (FAILED(m_pPS->Compile(TEXT_PS)))
	{
		OutputDebugStringA("TextShader::Init() PixelShader Compile Failed\n");
		UnInit();
		return false;
	}
	return true;
}

void TextShader::UnInit()
{
	SAFE_DELETE(m_pVS);
	SAFE_DELETE(m_pPS);
}

void TextShader::SetScreenSize(float width, float height)
{
	if (!m_pVS) return;
	float data[4] = { width,height,0.0f,0.0f };
	m_pVS->WriteBuffer(0, data);
}

void TextShader::SetTexture(Texture* texture)
{
	if (!m_pPS) return;
	m_pPS->SetTexture(0, texture);
}

void TextShader::Bind()
{
	if (m_pVS) m_pVS->Bind();
	if (m_pPS) m_pPS->Bind();
}