// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x275600 NiPointLight::SetLightAttenuation
// Adapted bodies: none
#include "NiPointLight_275600.h"

// Configure constant, linear, and quadratic attenuation terms for a point light from settings and radius.
void NiPointLight::SetLightAttenuation(NiLight* a_light, std::uint32_t a_radius)
{
    if (!a_light) {
        return;
    }
    NiPointLight* pointLight = NiDynamicCastPointLight(a_light);
    if (!pointLight) {
        return;
    }

    pointLight->constAttenuation = (g_attenuationFlags & 1) != 0 ? g_fConstAttenValue : 0.0f;
    pointLight->linearAttenuation = 0.0f;
    pointLight->quadraticAttenuation = 0.0f;

    if ((g_attenuationFlags & 2) != 0
        || (g_tes->interiorCell != nullptr && g_bUseAttenSettings == 1)) {
        const float scaled = static_cast<float>(a_radius) * g_fLinearRadiusMult;
        switch (g_iLinearMethod) {
        case 0:
            pointLight->linearAttenuation = g_fLinearValue;
            break;
        default:
            pointLight->linearAttenuation = (scaled != 0.0f) ? (g_fLinearValue / scaled) : 0.01f;
            break;
        case 2:
            pointLight->linearAttenuation = (scaled != 0.0f) ? (g_fLinearValue / (scaled * scaled)) : 0.01f;
            break;
        }
    }

    if ((g_attenuationFlags & 4) != 0
        || (g_tes->interiorCell == nullptr && g_bUseAttenSettings == 1)) {
        const std::uint32_t quadMethod = g_iQuadMethod;
        const float scaled = static_cast<float>(a_radius) * g_fQuadRadiusMult;
        switch (quadMethod) {
        case 0:
            pointLight->quadraticAttenuation = g_fQuadValue;
            break;
        case 1:
            pointLight->quadraticAttenuation = (scaled != 0.0f) ? (g_fQuadValue / static_cast<float>(a_radius)) : 0.01f;
            break;
        default:
            pointLight->quadraticAttenuation = (scaled != 0.0f) ? (g_fQuadValue / (scaled * scaled)) : 0.01f;
            break;
        }
    }
}
