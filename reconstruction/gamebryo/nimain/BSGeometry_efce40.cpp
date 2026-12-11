// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0xefce40 BSGeometry::dtor_deleting
// CI hash: 0xefce40 ??_GBSGeometry@@UEAAPEAXI@Z
// Adapted bodies: none
#include <intrin.h>
#include "BSGeometry_efce40.h"

// Release the intrusive shared block, skin instance, property pointers, and base NiAVObject.
BSGeometry::~BSGeometry()
{
    if (unknown140) {
        // volatile: atomic reference-count decrement on shared block
        const std::uint32_t prev = _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&unknown140->refCount), -1);
        if (prev == 1) {
            // NOTE: original binary passes size 2 to sized operator delete for this shared block.
            ::operator delete(unknown140, 2);
            unknown140 = nullptr;
        }
    }
}
