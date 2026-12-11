// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x1575500 BSMultiIndexTriShape::dtor_deleting
// CI hash: 0x1575500 ??_GBSMultiIndexTriShape@@UEAAPEAXI@Z
// Adapted bodies: none
#include "BSMultiIndexTriShape_1575500.h"

// Release the alternate index buffer; member and base destructors follow.
BSMultiIndexTriShape::~BSMultiIndexTriShape()
{
    if (altIndexBuffer) {
        BSGraphics::renderer.ReleaseIndexBuffer(altIndexBuffer);
        altIndexBuffer = nullptr;
    }
}
