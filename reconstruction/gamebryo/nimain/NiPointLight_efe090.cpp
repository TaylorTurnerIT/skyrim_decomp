// Source exposure: mixed (community declarations; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// AutoMemContext: SYMBOLS(fo4-pdb)
// 0xefe090 NiPointLight::CreateClone
// Adapted bodies: none
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
#include "NiPointLight_efe090.h"

#include "bscore/AutoMemContext.h"

// Allocates and copies a NiPointLight clone under its memory context.
NiObject* NiPointLight::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(0x3D);
    NiPointLight* clone = new NiPointLight();
    CopyMembers(clone, a_cloning);
    return clone;
}
