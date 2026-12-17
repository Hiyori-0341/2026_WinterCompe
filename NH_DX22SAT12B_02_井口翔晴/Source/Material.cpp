#include "Material.h"

namespace
{
    const MaterialInfo MATERIAL_TABLE[] =
    {
        { "Jelly",      { 0.30f, 0.90f, 0.40f, 1.0f}},
		{ "MagicShard", { 0.60f, 0.30f, 1.00f, 1.0f}}, 

    };
}

const MaterialInfo& GetMaterialInfo(MaterialID id)
{
    return MATERIAL_TABLE[static_cast<int>(id)];
}
