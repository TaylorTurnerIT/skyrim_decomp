// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xefe000 BSDynamicTriShape::dtor_deleting
// CI hash: 0xefe000 ??_GBSDynamicTriShape@@UEAAPEAXI@Z
// Adapted bodies: none
#include "BSDynamicTriShape_efe000.h"

// Release dynamic vertex data and renderer tri-shape resources before destroying BSTriShape.
BSDynamicTriShape::~BSDynamicTriShape()
{
    if (dynamicData) {
        NiFree(dynamicData);
    }
    if (rendererData) {
        g_renderer->DestroyDynamicTriShape(rendererData);
        rendererData = nullptr;
    }
}
