// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// AutoMemContext: SYMBOLS(fo4-pdb)
// 0xf7e4c0 NiLightColorController::CreateClone
// Adapted bodies: none
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
#include "NiLightColorController_f7e4c0.h"

#include "bscore/AutoMemContext.h"

// Allocates and copies a NiLightColorController clone under its memory context.
NiObject* NiLightColorController::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(0x3F);
    NiLightColorController* clone = new NiLightColorController();
    CopyMembers(clone, a_cloning);
    return clone;
}
