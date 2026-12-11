// Source exposure: mixed (community declarations; image RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the declarations and layout
// follow the accepted shared BSLightingShaderMaterialBase header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSLightingShaderMaterialParallaxOcc, GetTextures, heightTexture: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// GetTextures: SYMBOLS(fo4-pdb); sibling symbol candidate, not evidence of identity
// GetTextures: SYMBOLS(tesv-2013-map); sibling symbol candidate, not evidence of identity
#pragma once

#include <cstdint>

#include "BSLightingShaderMaterialBase.h"

class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase
{
public:
    // NG declares GetTextures() returning void; the image returns the count of filled slots and
    // takes the output array in RDX.
    std::uint32_t GetTextures(NiSourceTexture** a_textures);  // compared: 0x15265a0

    NiPointer<NiSourceTexture> heightTexture;  // A0
};
static_assert(sizeof(BSLightingShaderMaterialParallaxOcc) == 0xA8, "BSLightingShaderMaterialParallaxOcc size");
