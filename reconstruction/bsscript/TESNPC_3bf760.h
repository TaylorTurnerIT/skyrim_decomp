// Source exposure: mixed (community headers; CrashLogger PDB names; executable RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; TESNPC member names from community headers
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESNPC: EXE_RTTI
// TESNPC::SetFaceTexture, TESNPC::headRelatedData, HeadRelatedData, HeadRelatedData::hairColor, HeadRelatedData::faceDetails, BGSColorForm, BGSTextureSet: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// MemoryManager, MemoryManager::EnsureInit, MemoryManager::Allocate: CRASHLOGGER_PDB(59818@2026.10.24)
// g_memoryManager369a810, g_memoryManagerState369ac98, GetMemoryManager, HeapObject3bf760, TESNPC::unk000: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class BGSColorForm;
class BGSTextureSet;

class MemoryManager
{
public:
    void  EnsureInit(std::uint32_t* state);
    void* Allocate(std::uint32_t size, std::uint32_t alignment, bool alignedBlock);
};

extern MemoryManager g_memoryManager369a810;
extern std::uint32_t g_memoryManagerState369ac98;

// The memory manager, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (g_memoryManagerState369ac98 != 2) {
        g_memoryManager369a810.EnsureInit(&g_memoryManagerState369ac98);
    }
    return &g_memoryManager369a810;
}

// Objects of these types are allocated through the memory manager.
struct HeapObject3bf760
{
    static void* operator new(std::size_t bytes) throw() { return GetMemoryManager()->Allocate(static_cast<std::uint32_t>(bytes), 0, false); }
};

struct HeadRelatedData : public HeapObject3bf760
{
    HeadRelatedData() :
        hairColor(nullptr), faceDetails(nullptr) {}

    // 00
    BGSColorForm* hairColor;
    // 08
    BGSTextureSet* faceDetails;
};
static_assert(0x10 == sizeof(HeadRelatedData), "head data is two pointers");

class TESNPC
{
public:
    // Sets the face texture set, creating the head data record first when there is none and a set is given.
    void SetFaceTexture(BGSTextureSet* textureSet);

    // 000
    std::uint8_t unk000[0x1C8];
    // 1C8
    HeadRelatedData* headRelatedData;
};
static_assert(0x1C8 == offsetof(TESNPC, headRelatedData), "head data pointer offset");
