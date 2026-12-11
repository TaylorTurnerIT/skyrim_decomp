// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiAdditionalGeometryData, NiObject, NiRefObject: EXE_RTTI
// NiAdditionalGeometryData::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// MemoryManager, Deallocate: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiAGDDataStream, NiFree, g_memoryManager, g_memoryManagerGuard, InitMemoryManager, ms_totalObjects, ClearDataStream, numVertices, numStreams, dataStreams, dataBlockSize, dataBlock, ownsData, unknown00, unknown01, unknown02, unknown03, unknown04, unknown08, unknown10, unknown17, unknown24, unknown31, unknown32, unknown33: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

void NiFree(void* a_memory);

class MemoryManager
{
public:
    void Deallocate(void* a_memory, bool a_aligned);
};
extern MemoryManager g_memoryManager;
extern std::int32_t  g_memoryManagerGuard;
void InitMemoryManager(MemoryManager* a_manager, std::int32_t* a_guard);

class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        // Atomic decrement of the global live-object counter.
        _InterlockedDecrement(&ms_totalObjects);
    }

    static long ms_totalObjects;

    std::uint8_t unknown08[0x8];  // 08
};
static_assert(sizeof(NiRefObject) == 0x10, "NiRefObject size");

class NiObject : public NiRefObject
{
public:
    ~NiObject() override = default;
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

struct NiAGDDataStream
{
    static void operator delete[](void* a_ptr)
    {
        if (a_ptr) {
            if (g_memoryManagerGuard != 2) {
                InitMemoryManager(&g_memoryManager, &g_memoryManagerGuard);
            }
            g_memoryManager.Deallocate(a_ptr, false);
        }
    }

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
    ~NiAdditionalGeometryData() override;  // deleting dtor compared: 0xf1d5e0

    void ClearDataStream(std::uint32_t a_index)
    {
        if (a_index < numStreams && dataStreams) {
            NiAGDDataStream& stream = dataStreams[a_index];
            stream.unknown01 = 0;
            stream.unknown02 = 0;
            stream.unknown04 = 0;
            stream.unknown08 = 0;
            stream.unknown03 = 0;
        }
    }

    std::uint32_t    unknown10;       // 10
    std::uint16_t    numVertices;     // 14
    std::uint8_t     numStreams;      // 16
    std::uint8_t     unknown17;       // 17
    NiAGDDataStream* dataStreams;     // 18
    std::uint32_t    dataBlockSize;   // 20
    std::uint32_t    unknown24;       // 24
    void*            dataBlock;       // 28
    bool             ownsData;        // 30
    bool             unknown31;       // 31
    bool             unknown32;       // 32
    std::uint8_t     unknown33[0x5];  // 33
};
static_assert(sizeof(NiAdditionalGeometryData) == 0x38, "NiAdditionalGeometryData size");
