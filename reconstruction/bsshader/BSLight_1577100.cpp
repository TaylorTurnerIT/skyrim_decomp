// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x1577100 BSLight::PushGeometryListFence
// Adapted bodies: none
#include "BSLight_1577100.h"

// Push the fence node to the head of the geometry list under the temporary memory context.
void BSLight::PushGeometryListFence()
{
    ScopedMemoryContext guard(0x1F);
    geomList.PushFenceHead();
    geomListFence = geomList.head;
}
