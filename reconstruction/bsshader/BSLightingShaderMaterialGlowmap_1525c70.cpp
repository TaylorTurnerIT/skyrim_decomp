// Source exposure: mixed (community declarations; image RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the body follows the accepted
// BSLightingShaderMaterialEnvmap::GetTextures shape.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1525c70 BSLightingShaderMaterialGlowmap::GetTextures
// Adapted bodies: none.
#include "BSLightingShaderMaterialGlowmap_1525c70.h"

// Fills the caller's array with the non-null textures and returns how many slots were written.
std::uint32_t BSLightingShaderMaterialGlowmap::GetTextures(NiSourceTexture** a_textures)
{
    std::uint32_t count = 0;
    if (diffuseTexture) {
        a_textures[count++] = diffuseTexture._ptr;
    }
    if (normalTexture) {
        a_textures[count++] = normalTexture._ptr;
    }
    if (rimSoftLightingTexture) {
        a_textures[count++] = rimSoftLightingTexture._ptr;
    }
    if (specularBackLightingTexture) {
        a_textures[count++] = specularBackLightingTexture._ptr;
    }
    if (glowTexture) {
        a_textures[count] = glowTexture._ptr;
        return count + 1;
    }
    return count;
}
