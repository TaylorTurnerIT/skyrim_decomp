// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0x1574e40 BSMultiIndexTriShape::CreateClone
// Adapted bodies: none
#include "BSMultiIndexTriShape_1574e40.h"

// Allocate a cloned BSMultiIndexTriShape, copy base tri-shape members, and clone alternate index buffer state.
NiObject* BSMultiIndexTriShape::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(kCloneContext);
    auto* const clone = new BSMultiIndexTriShape();
    CopyMembers(clone, a_cloning);
    return clone;
}
