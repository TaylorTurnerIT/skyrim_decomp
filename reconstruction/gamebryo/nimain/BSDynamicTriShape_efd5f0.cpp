// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xefd5f0 BSDynamicTriShape::BSDynamicTriShape
// Adapted bodies: none
#include "BSDynamicTriShape_efd5f0.h"

// Initialize dynamic vertex buffer state and geometry type.
BSDynamicTriShape::BSDynamicTriShape() :
    dynamicData(nullptr),
    lock(),
    dataSize(0),
    frameCount(0)
{
    type = 4;
}
