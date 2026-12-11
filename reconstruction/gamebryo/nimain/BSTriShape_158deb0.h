// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTriShape, NiCloningProcess: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// sub_141333E80, MemoryManager::Allocate, MemoryManager::EnsureInit: CRASHLOGGER_PDB(59818@2026.10.24)
// MemoryManager, g_memoryManager, g_memoryManagerGuard, CopyMembers, BSSubIndexTriShapeLike, count168, data178, unknown08, unknown160, unknown16C: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

class NiCloningProcess;

class MemoryManager
{
public:
    void  EnsureInit(std::int32_t* a_guard);
    void* Allocate(std::size_t a_size, std::int32_t a_alignment, bool a_alignmentRequired);
};

extern MemoryManager g_memoryManager;
extern std::int32_t  g_memoryManagerGuard;

inline void* operator new[](std::size_t a_size)
{
    if (g_memoryManagerGuard != 2) {
        g_memoryManager.EnsureInit(&g_memoryManagerGuard);
    }
    return g_memoryManager.Allocate(a_size, 0, false);
}

class BSTriShape
{
public:
    virtual ~BSTriShape();

    void CopyMembers(BSTriShape* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unknown08[0x158];  // 008
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSSubIndexTriShapeLike : public BSTriShape
{
public:
    void sub_141333E80(BSSubIndexTriShapeLike* a_dest, NiCloningProcess& a_cloning);  // compared: 0x158deb0

    std::uint8_t   unknown160[0x08];  // 160
    std::uint32_t  count168;          // 168
    std::uint8_t   unknown16C[0x0C];  // 16C
    std::uint32_t* data178;           // 178
};
static_assert(offsetof(BSSubIndexTriShapeLike, count168) == 0x168, "count168 offset");
static_assert(offsetof(BSSubIndexTriShapeLike, data178) == 0x178, "data178 offset");
