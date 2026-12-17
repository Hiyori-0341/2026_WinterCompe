#pragma once
#include <DirectXMath.h>

// ‘fŞ‚Ìí—Ş
// “G‚²‚Æ‚ÉŒÅ—L‚Ì‘fŞ‚ğ—‚Æ‚·B
// í—Ş‚ğ‘‚â‚·ê‡‚Í‚±‚±‚É’Ç‰Á‚·‚é
enum class MaterialID
{
	Jelly,
	MagicShard,
	Count
};

// ‘fŞ‚Ì•\¦î•ñ
struct MaterialInfo
{
	const char* name;
	DirectX::XMFLOAT4 color;
};

const MaterialInfo& GetMaterialInfo(MaterialID id);