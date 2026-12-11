// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf04570 NiDirectionalLight::NiDirectionalLight
// Adapted bodies: none
#include "NiDirectionalLight_f04570.h"

// Constructs a directional light with default world direction along +X and zeroed effect color.
NiDirectionalLight::NiDirectionalLight() :
    NiLight(),
    effectColor()
{
    worldDir.x = 1.0f;
    worldDir.y = 0.0f;
    worldDir.z = 0.0f;
}
