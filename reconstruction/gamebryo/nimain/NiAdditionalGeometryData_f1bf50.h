// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiAdditionalGeometryData, NiObject: EXE_RTTI
// NiAdditionalGeometryData::IsEqual: CRASHLOGGER_PDB(59818@2026.10.24)
// NiObject::IsEqual: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiAGDDataStream, numVertices, numStreams, dataStreams, dataBlockSize, dataBlock, unknown00, unknown01, unknown02, unknown03, unknown04, unknown08, unknown10, unknown17, unknown24, unknown30: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiObject
{
public:
    virtual ~NiObject();
    virtual bool IsEqual(NiObject* a_object);

    std::uint8_t unknown08[0x8];  // 08
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

struct NiAGDDataStream
{
    std::uint8_t  unknown00;  // 00
    std::uint8_t  unknown01;  // 01
    std::uint8_t  unknown02;  // 02
    std::uint8_t  unknown03;  // 03
    std::uint32_t unknown04;  // 04
    std::uint32_t unknown08;  // 08
};
static_assert(sizeof(NiAGDDataStream) == 0xC, "NiAGDDataStream size");

class NiAdditionalGeometryData : public NiObject
{
public:
    bool IsEqual(NiObject* a_object) override;  // compared: 0xf1bf50

    std::uint32_t    unknown10;      // 10
    std::uint16_t    numVertices;    // 14
    std::uint8_t     numStreams;     // 16
    std::uint8_t     unknown17;      // 17
    NiAGDDataStream* dataStreams;    // 18
    std::uint32_t    dataBlockSize;  // 20
    std::uint32_t    unknown24;      // 24
    void*            dataBlock;      // 28
    std::uint8_t     unknown30[0x8]; // 30
};
static_assert(sizeof(NiAdditionalGeometryData) == 0x38, "NiAdditionalGeometryData size");
