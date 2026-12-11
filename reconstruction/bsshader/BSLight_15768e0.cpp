// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x15768e0 BSLight::IsInRange
// Adapted bodies: none
#include <cmath>
#include "BSLight_15768e0.h"

// Test whether a bounding sphere intersects this light's range.
bool BSLight::IsInRange(const NiBound& a_bound, NiLight* a_light, float a_radiusScale)
{
    if (!a_light) {
        a_light = light;
    }
    if (a_light->GetRTTI() == &NiRTTI_NiDirectionalLight) {
        return true;
    }
    const float dx = a_light->worldTranslate.x - a_bound.center.x;
    const float dy = a_light->worldTranslate.y - a_bound.center.y;
    const float dz = a_light->worldTranslate.z - a_bound.center.z;
    const NiPoint3& adjust = (g_renderMode == 0x16 || g_renderMode == 0x11)
        ? g_posAdjustState->posAdjust
        : g_zeroPoint;
    const float ax = dx + adjust.x;
    const float ay = dy + adjust.y;
    const float az = dz + adjust.z;
    const float dist = std::sqrt(ay * ay + ax * ax + az * az) - a_radiusScale * a_bound.radius;
    return dist < a_light->radius.x;
}
