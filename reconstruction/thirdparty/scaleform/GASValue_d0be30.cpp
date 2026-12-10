// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; no Scaleform SDK source was used.
// SPDX-License-Identifier: CC0-1.0
// 0xd0be30 GASValue::~GASValue
// CI hash: 0xd0be30 ??1GASValue@@QEAA@XZ
// Adapted bodies: none
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-noeh.json
#include "GASValue_d0be30.h"

// Releases what the value holds when its type is one that holds a reference (guess).
GASValue::~GASValue()
{
    if (type >= kFirstReferenceType) {
        DropRefs();
    }
}
