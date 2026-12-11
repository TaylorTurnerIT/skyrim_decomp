// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1b1c0 BSLODTriShape::CreateClone
// Adapted bodies: none
#include "BSLODTriShape_f1b1c0.h"

// Clone this BSLODTriShape under memory tag 0x3D and copy its LOD counts.
NiObject* BSLODTriShape::CreateClone(NiCloningProcess& a_cloning)
{
    TagScope768 scope(0x3D);
    BSLODTriShape* clone = new BSLODTriShape();
    CopyMembers(clone, a_cloning);
    return clone;
}
