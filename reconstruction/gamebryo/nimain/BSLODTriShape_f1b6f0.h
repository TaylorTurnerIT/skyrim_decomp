// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from pinned-image observations and CrashLogger PDB layouts.
// BSLODTriShape, BSLODTriShape::GetTriangleCountForLOD, lodTriangleCounts: CRASHLOGGER_PDB(59818@2026.10.24)
// unknown00, unknown144: GUESS(low) STANDIN
#pragma once

#include <cstdint>

class BSLODTriShape
{
public:
    std::uint32_t GetTriangleCountForLOD(std::uint32_t a_lod);  // compared: 0xf1b6f0

    std::uint8_t  unknown00[0x138];      // 000
    std::uint32_t lodTriangleCounts[3];  // 138
    std::uint32_t unknown144;            // 144
};
static_assert(sizeof(BSLODTriShape) == 0x148, "BSLODTriShape size");
