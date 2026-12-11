// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf7eaf0 NiLightColorController::Func61_140CEB130
// Adapted bodies: none
#include "NiLightColorController_f7eaf0.h"

// Reads the target light's ambient or diffuse color into a point output.
void NiLightColorController::Func61_140CEB130(NiPoint3& a_value)
{
    if (target) {
        NiColor color;
        if (GetAmbient()) {
            color = target->ambient;
        } else {
            color = target->diffuse;
        }
        a_value.x = color.red;
        a_value.y = color.green;
        a_value.z = color.blue;
    }
}
