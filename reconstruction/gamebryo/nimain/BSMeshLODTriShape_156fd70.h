// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from the pinned image listing; names as labelled below.
// BSMeshLODTriShape, NiSkinInstance, NiSkinPartition: EXE_RTTI
// BSMeshLODTriShape::HasDrawableLOD, BSMeshLODTriShape::GetTriangleCountForLOD, NiSkinPartition::HasPartitionForLOD, skinInstance, skinPartition: CRASHLOGGER_PDB(59818@2026.10.24)
// kSingleLevelFlag, unknown00, unknown138: GUESS(low)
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

class BSMeshLODTriShape
{
public:
    static constexpr std::uint32_t kSingleLevelFlag = 0x80;

    bool          HasDrawableLOD(std::uint32_t a_lod1, std::uint32_t a_lod2, bool a_checkSecond);  // compared: 0x156fd70
    std::uint32_t GetTriangleCountForLOD(std::uint32_t a_lod);

    std::uint8_t    unknown00[0x130];   // 00
    NiSkinInstance* skinInstance;       // 130
    std::uint8_t    unknown138[0x38];   // 138
};
static_assert(offsetof(BSMeshLODTriShape, skinInstance) == 0x130, "BSMeshLODTriShape::skinInstance offset");
