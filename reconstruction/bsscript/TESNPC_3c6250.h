// Source exposure: mixed (community headers; CrashLogger PDB names; executable RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; TESNPC member names from community headers
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESNPC: EXE_RTTI
// TESActorBaseData::SetActorBaseFlag: CRASHLOGGER_PDB(59818@2026.10.24)
// TESNPC::sounds, TESNPC::Sounds, Sounds::creatureSounds, TESActorBaseData, TESActorBaseData::actorData, ACTOR_BASE_DATA, ACTOR_BASE_DATA::actorBaseFlags: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// MemoryManager, MemoryManager::EnsureInit, MemoryManager::Allocate: CRASHLOGGER_PDB(59818@2026.10.24)
// TESNPC::Function3c6250, TESNPC::GetOwnCreatureSounds, TESNPC::unk000, TESNPC::unk040, TESActorBaseData::unk00, ACTOR_BASE_DATA::unk04, ACTOR_BASE_DATA::kFlagBit8, ACTOR_BASE_DATA::TestFlagBit: GUESS(low)
// CreatureSounds::soundArrays: GUESS(low)
// g_memoryManager369a810, g_memoryManagerState369ac98, GetMemoryManager, mask, set, markChanged, flags, bit: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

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

struct ACTOR_BASE_DATA
{
    static constexpr std::uint32_t kFlagBit8 = 8;

    // Bit number bit of the flag word, read by value.
    static bool TestFlagBit(std::uint32_t flags, std::uint32_t bit) { return ((flags >> bit) & 1u) != 0; }

    // 00
    std::uint32_t actorBaseFlags;
    // 04
    std::uint32_t unk04;
};

class TESActorBaseData
{
public:
    // Sets or clears mask in the base flags.
    void SetActorBaseFlag(std::uint32_t mask, bool set, bool markChanged);

    // 00
    void* unk00;
    // 08
    ACTOR_BASE_DATA actorData;
};

class CreatureSounds
{
public:
    static void* operator new(std::size_t bytes) throw() { return GetMemoryManager()->Allocate(static_cast<std::uint32_t>(bytes), 0, false); }

    CreatureSounds();

    // 00
    void* soundArrays[0x8];
};
static_assert(sizeof(CreatureSounds) == 0x40, "the creature sound record is 0x40 bytes");

class TESNPC
{
public:
    struct Sounds
    {
        // 00
        CreatureSounds* creatureSounds;
    };

    // The sound record when flag bit 8 is set, otherwise null.
    CreatureSounds* GetOwnCreatureSounds()
    {
        return ACTOR_BASE_DATA::TestFlagBit(actorBase.actorData.actorBaseFlags, ACTOR_BASE_DATA::kFlagBit8) ? sounds.creatureSounds : nullptr;
    }

    // Returns the creature sound record; when flag bit 8 is clear or the record is missing, sets the flag and stores a fresh record first.
    CreatureSounds* Function3c6250();

    // 000
    std::uint8_t unk000[0x30];
    // 030
    TESActorBaseData actorBase;
    // 040
    std::uint8_t unk040[0x1C0];
    // 200
    Sounds sounds;
};
static_assert(offsetof(TESNPC, actorBase) == 0x30, "the actor base data sits at 0x30");
static_assert(offsetof(TESNPC, sounds) == 0x200, "the sounds sit at 0x200");
