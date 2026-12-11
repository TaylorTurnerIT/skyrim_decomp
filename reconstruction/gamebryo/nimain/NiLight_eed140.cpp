// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xeed140 NiLight::ctor
// Adapted bodies: none
#include "NiLight_eed140.h"

// Constructs a base light with unit fade and white ambient, diffuse, and specular/radius colors.
NiLight::NiLight() :
    NiAVObject(),
    ambient(),
    diffuse(),
    radius(),
    unk138(0)
{
    fade = 1.0f;
    ambient.red = 1.0f;
    ambient.green = 1.0f;
    ambient.blue = 1.0f;
    diffuse.red = 1.0f;
    diffuse.green = 1.0f;
    diffuse.blue = 1.0f;
    radius.red = 1.0f;
    radius.green = 1.0f;
    radius.blue = 1.0f;
}
