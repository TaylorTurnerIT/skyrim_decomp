// Source exposure: mixed (community declarations; sibling symbol names; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the comparison shape follows the
// accepted BSMultiBoundAABB::IsEqual and BSMultiBoundSphere::IsEqual units.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast.json
// 0x10025e0 BSMultiBoundCapsule::IsEqual
// Adapted bodies: none.
#include "BSMultiBoundCapsule_10025e0.h"

// IsEqual: SYMBOLS(fo4-pdb) CRASHLOGGER_PDB(59818@2026.10.24)
// Compares the shared shape data, both capsule end points and the radius.
bool BSMultiBoundCapsule::IsEqual(NiObject* a_object)
{
    bool equal = IsEqualBase(reinterpret_cast<NiObject*>(this), a_object);
    if (equal) {
        auto other = reinterpret_cast<BSMultiBoundCapsule*>(a_object);
        const bool pointsA = pointA.x == other->pointA.x && pointA.y == other->pointA.y &&
                             pointA.z == other->pointA.z;
        const bool pointsB = pointB.x == other->pointB.x && pointB.y == other->pointB.y &&
                             pointB.z == other->pointB.z;
        equal = pointsA & pointsB;
        if (radius != other->radius) {
            equal = false;
        }
    }
    return equal;
}
