// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSLODTriShape, NiTriShape, MemoryManager::Allocate: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// MemoryManager::EnsureInit, lodTriangleCounts: CRASHLOGGER_PDB(59818@2026.10.24)
// BSLODTriShape::Functionf1b780, MemoryManager, g_memoryManager, g_memoryManagerState, g_tlsTag768, TagScope768, saved, unknown08, unknown108, unknown109, unknown144: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

extern __declspec(thread) std::uint32_t g_tlsTag768;

class TagScope768
{
public:
    explicit TagScope768(std::uint32_t a_tag) :
        saved(g_tlsTag768)
    {
        g_tlsTag768 = a_tag;
    }

    ~TagScope768()
    {
        g_tlsTag768 = saved;
    }

private:
    std::uint32_t saved;
};

class MemoryManager
{
public:
    void  EnsureInit(std::uint32_t* a_state);
    void* Allocate(std::uint32_t a_size, std::int32_t a_alignment, bool a_alignmentRequired);
};

extern MemoryManager g_memoryManager;
extern std::uint32_t g_memoryManagerState;

class NiTriShape
{
public:
    NiTriShape();
    virtual ~NiTriShape();

    std::uint8_t unknown08[0x100];   // 008
    std::uint8_t unknown108;         // 108
    std::uint8_t unknown109[0x2F];   // 109
};
static_assert(sizeof(NiTriShape) == 0x138, "NiTriShape size");

class BSLODTriShape : public NiTriShape
{
public:
    static void* operator new(std::size_t a_size)
    {
        if (g_memoryManagerState != 2) {
            g_memoryManager.EnsureInit(&g_memoryManagerState);
        }
        return g_memoryManager.Allocate(static_cast<std::uint32_t>(a_size), 0, false);
    }

    BSLODTriShape()
    {
        unknown108 = 3;
    }

    static BSLODTriShape* Functionf1b780();  // compared: 0xf1b780

    std::uint32_t lodTriangleCounts[3];  // 138
    std::uint32_t unknown144;            // 144
};
static_assert(sizeof(BSLODTriShape) == 0x148, "BSLODTriShape size");
