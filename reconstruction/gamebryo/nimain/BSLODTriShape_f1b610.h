// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiSkinInstance, NiSkinPartition, skinPartition: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSLODTriShape, BSLODTriShape::HasDrawableLOD, BSLODTriShape::GetTriangleCountForLOD, NiSkinPartition::HasPartitionForLOD: CRASHLOGGER_PDB(59818@2026.10.24)
// skinInstance, unknown00, unknown130: GUESS(low) STANDIN
#pragma once

#include <cstdint>

class NiSkinPartition
{
public:
    bool HasPartitionForLOD(std::uint32_t a_singleLevel, std::uint32_t a_lod);
};

class NiSkinInstance
{
public:
    std::uint8_t     unknown00[0x18];  // 00
    NiSkinPartition* skinPartition;    // 18
};

class BSLODTriShape
{
public:
    std::uint32_t GetTriangleCountForLOD(std::uint32_t a_lod);
    bool          HasDrawableLOD(std::uint32_t a_lod0, std::uint32_t a_lod1, bool a_checkSecond);  // compared: 0xf1b610

    std::uint8_t    unknown00[0x128];   // 000
    NiSkinInstance* skinInstance;       // 128
    std::uint8_t    unknown130[0x18];   // 130
};
static_assert(sizeof(BSLODTriShape) == 0x148, "BSLODTriShape size");
