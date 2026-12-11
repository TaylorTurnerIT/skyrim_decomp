// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// AutoMemContext: SYMBOLS(fo4-pdb)
// 0xf042e0 NiDirectionalLight::CreateClone
// Adapted bodies: none
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
#include "NiDirectionalLight_f042e0.h"

#include "bscore/AutoMemContext.h"

// Allocates and copies a NiDirectionalLight clone under its memory context.
NiObject* NiDirectionalLight::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(0x3D);
    NiDirectionalLight* clone = new NiDirectionalLight();
    CopyMembers(clone, a_cloning);
    return clone;
}
