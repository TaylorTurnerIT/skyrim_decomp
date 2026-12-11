// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// AutoMemContext: SYMBOLS(fo4-pdb)
// 0xf0f510 NiAmbientLight::CreateClone
// Adapted bodies: none
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
#include "NiAmbientLight_f0f510.h"

#include "bscore/AutoMemContext.h"

// Allocates and copies a NiAmbientLight clone under its memory context.
NiObject* NiAmbientLight::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(0x3D);
    NiAmbientLight* clone = new NiAmbientLight();
    CopyMembers(clone, a_cloning);
    return clone;
}
