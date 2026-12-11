// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from the pinned image listing; names as labelled below.
// BSLODMultiIndexTriShape, NiSkinInstance, NiSkinPartition: EXE_RTTI
// BSLODMultiIndexTriShape::HasDrawableLOD, BSLODMultiIndexTriShape::GetTriangleCountForLOD, NiSkinPartition::HasPartitionForLOD, skinInstance, skinPartition: CRASHLOGGER_PDB(59818@2026.10.24)
// kSingleLevelFlag, unknown00, unknown138, unknown1D8: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiSkinPartition
{
public:
    bool HasPartitionForLOD(std::uint32_t a_singleLevel, std::uint32_t a_level);
};

class NiSkinInstance
{
public:
    std::uint8_t     unknown00[0x18];  // 00
    NiSkinPartition* skinPartition;    // 18
};

class BSLODMultiIndexTriShape
{
public:
    static constexpr std::uint32_t kSingleLevelFlag = 0x80;

    bool          HasDrawableLOD(std::uint32_t a_lod1, std::uint32_t a_lod2, std::uint32_t a_segment, bool a_checkSecond);  // compared: 0x158a710
    std::uint32_t GetTriangleCountForLOD(std::uint32_t a_lod, std::uint32_t a_segment);

    std::uint8_t    unknown00[0x130];   // 00
    NiSkinInstance* skinInstance;       // 130
    std::uint8_t    unknown138[0xA0];   // 138
    std::uint32_t   unknown1D8[0x6];    // 1D8
};
static_assert(offsetof(BSLODMultiIndexTriShape, skinInstance) == 0x130, "BSLODMultiIndexTriShape::skinInstance offset");
