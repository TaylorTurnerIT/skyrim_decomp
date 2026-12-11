// Source exposure: mixed (community declarations; image RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the body follows the accepted
// BSLightingShaderMaterialEnvmap::GetTextures shape.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x15265a0 BSLightingShaderMaterialParallaxOcc::GetTextures
// Adapted bodies: none.
#include "BSLightingShaderMaterialParallaxOcc_15265a0.h"

// Fills the caller's array with the non-null textures and returns how many slots were written.
std::uint32_t BSLightingShaderMaterialParallaxOcc::GetTextures(NiSourceTexture** a_textures)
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
    if (heightTexture) {
        a_textures[count] = heightTexture._ptr;
        return count + 1;
    }
    return count;
}
