// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from pinned-image observations and CrashLogger PDB layouts.
// 0xf1b6f0 BSLODTriShape::GetTriangleCountForLOD
// Adapted bodies: none
#include "BSLODTriShape_f1b6f0.h"

// Return the triangle count for a single flagged LOD or the sum up to a_lod.
std::uint32_t BSLODTriShape::GetTriangleCountForLOD(std::uint32_t a_lod)
{
    std::uint32_t total = 0;
    if ((a_lod & 0x80u) > 0u) {
        return lodTriangleCounts[a_lod & ~0x80u];
    }

    for (std::uint32_t i = 0; i < a_lod; ++i) {
        total += lodTriangleCounts[i];
    }
    return total;
}
