// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x150f2b0 BSTriShape::AttachToLights
// Adapted bodies: none
#include "BSTriShape_150f2b0.h"

bool BSTriShape::AttachToLights(void*, BSLight** a_lights)
{
    BSShaderProperty* shader = shaderProperty;
    if (shader && shader->lightData) {
        shader->lightData->PushLightListFence();
        if (a_lights[0]) {
            std::size_t i = 0;
            do {
                if (a_lights[i]) {
                    a_lights[i]->AttachGeometry(this);
                }
            } while (a_lights[++i]);
        }
        shader->lightData->PopLightListFence(this);
        flags |= kLightsAttachedFlag;
    }
    return true;
}
