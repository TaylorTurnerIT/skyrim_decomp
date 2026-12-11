// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf7ef20 NiLightDimmerController::Update
// Adapted bodies: none
// Recipe: reconstruction/recipes/o2-fpfast.json
#include "NiLightDimmerController_f7ef20.h"

// Evaluates the dimmer interpolator and updates the target light's fade value.
void NiLightDimmerController::Update(const NiUpdateData& a_data)
{
    if (ShouldSkipUpdate(a_data)) {
        if (!interpolator || !interpolator->AlwaysUpdate()) {
            return;
        }
    }

    if (interpolator) {
        float value;
        if (interpolator->Update(scaledTime, target, value)) {
            if (target) {
                NiDynamicCast(target)->fade = value;
            }
        }
    }
}
