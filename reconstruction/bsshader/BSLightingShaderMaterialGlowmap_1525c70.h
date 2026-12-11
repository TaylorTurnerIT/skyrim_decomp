// Source exposure: mixed (community declarations; image RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the declarations and layout
// follow the accepted shared BSLightingShaderMaterialBase header.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSLightingShaderMaterialGlowmap, GetTextures, glowTexture: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstdint>

#include "BSLightingShaderMaterialBase.h"

class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase
{
public:
    // NG declares GetTextures() returning void; the image returns the count of filled slots and
    // takes the output array in RDX.
    std::uint32_t GetTextures(NiSourceTexture** a_textures);  // compared: 0x1525c70

    NiPointer<NiSourceTexture> glowTexture;  // A0
};
static_assert(sizeof(BSLightingShaderMaterialGlowmap) == 0xA8, "BSLightingShaderMaterialGlowmap size");
