// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// TESQuest: EXE_RTTI
// TESQuest::FindAliasData: CRASHLOGGER_PDB(59818@2026.10.24)
// AliasLock3d8610, AliasLock3d8610::LockForRead, AliasLock3d8610::UnlockForRead, AliasLockGuard3d8610, AliasEntry3d8610, AliasTable3d8610, HashKeyce2570, BGSBaseAlias, key, value, next, capacity, sentinel, entries, unk00, unk08, unk10, unk20, TESQuest::vftable, TESQuest::unk08, TESQuest::aliasTable, TESQuest::aliasLock, TESQuest::unk0D8: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class BGSBaseAlias;

struct AliasEntry3d8610
{
    std::uint32_t key;
    BGSBaseAlias* value;
    AliasEntry3d8610* next;
};
static_assert(0x18 == sizeof(AliasEntry3d8610), "entry stride");

// Hashes a 32 bit key into the out word.
void HashKeyce2570(std::uint32_t* hashOut, std::uint32_t key);

// A chained hash table from a 32 bit word to an alias pointer.
struct AliasTable3d8610
{
    std::uint8_t unk00[0xC];
    // 0C
    std::uint32_t capacity;
    std::uint8_t unk10[8];
    // 18
    AliasEntry3d8610* sentinel;
    std::uint8_t unk20[8];
    // 28
    AliasEntry3d8610* entries;
};
static_assert(0x30 == sizeof(AliasTable3d8610), "table header size");

struct AliasLock3d8610
{
    void LockForRead();
    void UnlockForRead();

    std::uint32_t writerThread;
    std::uint32_t lockWord;
};

// Holds the read lock for its lifetime.
class AliasLockGuard3d8610
{
public:
    explicit AliasLockGuard3d8610(AliasLock3d8610* lockToHold) : held(lockToHold) { held->LockForRead(); }
    ~AliasLockGuard3d8610()
    {
        if (held) {
            held->UnlockForRead();
        }
    }

private:
    AliasLock3d8610* held;
};

class TESQuest
{
public:
    // Looks up an alias by its id under the alias read lock; returns null when absent.
    BGSBaseAlias* FindAliasData(std::uint32_t aliasId);

    void* vftable;
    std::uint8_t unk08[0x98];
    // A0
    AliasTable3d8610 aliasTable;
    // D0
    AliasLock3d8610 aliasLock;
    std::uint8_t unk0D8[0x190];
};

static_assert(offsetof(TESQuest, aliasTable) == 0xA0, "alias table at 0xA0");
static_assert(offsetof(TESQuest, aliasLock) == 0xD0, "alias lock at 0xD0");
