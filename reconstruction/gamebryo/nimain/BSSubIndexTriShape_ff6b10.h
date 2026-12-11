// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSSubIndexTriShape, BSTriShape, MemoryManager, MemoryManager::Deallocate: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSSubIndexTriShape::dtor_deleting, MemoryManager::EnsureInit, segmentData, numSegments, unkSegCount: CRASHLOGGER_PDB(59818@2026.10.24)
// MemoryFree, SegmentArray, segments, g_memoryManager, g_memoryManagerState, unknown08, unknown170: GUESS(low) STANDIN
#pragma once

#include <cstdint>

class MemoryManager
{
public:
    void EnsureInit(std::uint32_t* a_state);
    void Deallocate(void* a_mem, bool a_alignmentRequired);
};

extern MemoryManager g_memoryManager;
extern std::uint32_t g_memoryManagerState;

inline void MemoryFree(void* a_ptr)
{
    if (g_memoryManagerState != 2) {
        g_memoryManager.EnsureInit(&g_memoryManagerState);
    }
    g_memoryManager.Deallocate(a_ptr, false);
}

struct SegmentArray
{
    ~SegmentArray()
    {
        MemoryFree(segmentData);
    }

    void*         segmentData;  // 00
    std::uint32_t numSegments;  // 08
    std::uint32_t unkSegCount;  // 0C
};

class BSTriShape
{
public:
    virtual ~BSTriShape();

    std::uint8_t unknown08[0x158];  // 008
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSSubIndexTriShape : public BSTriShape
{
public:
    ~BSSubIndexTriShape() override;  // compared: 0xff6b10 (scalar deleting destructor)

    SegmentArray segments;         // 160
    std::uint8_t unknown170[0x8];  // 170
};
static_assert(sizeof(BSSubIndexTriShape) == 0x178, "BSSubIndexTriShape size");
