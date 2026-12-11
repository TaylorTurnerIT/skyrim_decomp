// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1b780 BSLODTriShape::Functionf1b780
// Adapted bodies: none
#include "BSLODTriShape_f1b780.h"

// Allocate and construct a BSLODTriShape under memory tag 0x3D (second factory copy alongside 0xf1b420).
BSLODTriShape* BSLODTriShape::Functionf1b780()
{
    TagScope768 scope(0x3D);
    return new BSLODTriShape();
}
