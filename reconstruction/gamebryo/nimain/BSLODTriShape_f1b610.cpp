// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1b610 BSLODTriShape::HasDrawableLOD
// Adapted bodies: none
#include "BSLODTriShape_f1b610.h"

// Check whether either requested LOD level has drawable skin partitions or triangles.
bool BSLODTriShape::HasDrawableLOD(std::uint32_t a_lod0, std::uint32_t a_lod1, bool a_checkSecond)
{
    bool result = true;
    bool hasFirst;
    if (skinInstance) {
        hasFirst = skinInstance->skinPartition->HasPartitionForLOD((a_lod0 >> 7) & 1u, a_lod0 & ~0x80u);
    } else {
        hasFirst = GetTriangleCountForLOD(a_lod0) != 0;
    }

    bool hasSecond = a_checkSecond;
    if (a_checkSecond) {
        if (skinInstance) {
            hasSecond = skinInstance->skinPartition->HasPartitionForLOD((a_lod1 >> 7) & 1u, a_lod1 & ~0x80u);
        } else {
            hasSecond = GetTriangleCountForLOD(a_lod1) != 0;
        }
    }

    if (!hasFirst && !hasSecond) {
        result = false;
    }
    return result;
}
