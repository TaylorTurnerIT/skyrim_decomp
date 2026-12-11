// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from the pinned image listing; names as labelled in the header.
// 0x158a710 BSLODMultiIndexTriShape::HasDrawableLOD
// Adapted bodies: none
#include "BSLODMultiIndexTriShape_158a710.h"

// Check whether the requested LOD levels have drawable geometry for a segment.
bool BSLODMultiIndexTriShape::HasDrawableLOD(std::uint32_t a_lod1, std::uint32_t a_lod2, std::uint32_t a_segment, bool a_checkSecond)
{
    bool result = true;
    bool hasFirst;
    if (skinInstance) {
        hasFirst = skinInstance->skinPartition->HasPartitionForLOD(
            (a_lod1 & kSingleLevelFlag) != 0,
            a_lod1 & ~kSingleLevelFlag);
    } else {
        hasFirst = GetTriangleCountForLOD(a_lod1, a_segment) != 0;
    }

    if (a_checkSecond) {
        if (skinInstance) {
            a_checkSecond = skinInstance->skinPartition->HasPartitionForLOD(
                (a_lod2 & kSingleLevelFlag) != 0,
                a_lod2 & ~kSingleLevelFlag);
        } else {
            a_checkSecond = GetTriangleCountForLOD(a_lod2, a_segment) != 0;
        }
    }

    if (!hasFirst && !a_checkSecond) {
        result = false;
    }
    return result;
}
