// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1576870 BSLight::ClearGeometryList
// Adapted bodies: none
#include "BSLight_1576870.h"

// Detach this light from every geometry entry in the list, then clear the list.
void BSLight::ClearGeometryList()
{
    BSTriShapeListItem* pos = geomList.head;
    while (pos) {
        BSTriShape* shape = geomList.GetNext(pos);
        if (shape) {
            BSShaderPropertyLightData* lightData = shape->shaderProperty->lightData;
            if (lightData) {
                lightData->RemoveLight(this);
            }
        }
    }
    geomList.RemoveAll();
}
