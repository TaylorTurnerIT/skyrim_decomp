// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1b420 BSLODTriShape::Create
// Adapted bodies: none
#include "BSLODTriShape_f1b420.h"

// Allocate and construct a BSLODTriShape under memory tag 0x3D.
BSLODTriShape* BSLODTriShape::Create()
{
    TagScope768 scope(0x3D);
    return new BSLODTriShape();
}
