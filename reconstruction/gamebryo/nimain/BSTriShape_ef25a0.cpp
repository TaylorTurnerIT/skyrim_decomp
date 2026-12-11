// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xef25a0 BSTriShape::dtor_deleting
// CI hash: 0xef25a0 ??_GBSTriShape@@UEAAPEAXI@Z
// Adapted bodies: none
#include "BSTriShape_ef25a0.h"

BSTriShape::~BSTriShape()
{
    if (rendererData) {
        g_renderer->DestroyTriShape(rendererData);
        rendererData = nullptr;
    }
}
