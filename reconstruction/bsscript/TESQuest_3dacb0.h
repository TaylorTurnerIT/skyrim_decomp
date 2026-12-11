// Source exposure: mixed (the pinned image listing, CrashLogger PDB names, names from the 2013 linker map).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// TESQuest, BGSDialogueBranch: EXE_RTTI
// TESQuest::branchedDialogue: CRASHLOGGER_PDB(59818@2026.10.24)
// NoOpPreviousValueFunctor, SetAtImpl: SYMBOLS(tesv-2013-map)
// TESQuest::Function3dacb0, BranchTable3dacb0, BranchTableCore3dacb0, Entry, table, TopicList3dacb0, HashKeyce25f0, Contains, Insert, key, value, topics, chain, capacity, sentinel, entries, unk00, unk08, unk18, TESQuest::vftable, TESQuest::unk08, TESQuest::unk178: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class BGSDialogueBranch;
class TopicList3dacb0;

// Hashes the eight bytes of a pointer key into the out word.
void HashKeyce25f0(std::uint32_t& hashOut, const void* key);

// The scatter table part of a hash map from a dialogue branch to its topic list.
struct BranchTableCore3dacb0
{
    struct Entry
    {
        BGSDialogueBranch* key;
        TopicList3dacb0* topics;
        Entry* chain;
    };

    struct NoOpPreviousValueFunctor
    {
    };

    // Walks the key's bucket chain.
    bool Contains(BGSDialogueBranch* key) const
    {
        std::uint32_t hash;
        HashKeyce25f0(hash, key);
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry->chain) {
                do {
                    if (entry->key == key) {
                        return true;
                    }
                    entry = entry->chain;
                } while (entry != sentinel);
            }
        }
        return false;
    }

    bool SetAtImpl(BGSDialogueBranch* const& key, TopicList3dacb0* const& value, NoOpPreviousValueFunctor& previous);

    void Insert(BGSDialogueBranch* const& key, TopicList3dacb0* const& value)
    {
        NoOpPreviousValueFunctor previous;
        SetAtImpl(key, value, previous);
    }

    std::uint32_t unk00;
    // 04
    std::uint32_t capacity;
    std::uint32_t unk08[2];
    // 10
    Entry* sentinel;
    std::uint64_t unk18;
    // 20
    Entry* entries;
};
static_assert(0x18 == sizeof(BranchTableCore3dacb0::Entry), "entry stride");
static_assert(0x28 == sizeof(BranchTableCore3dacb0), "table core size");

// A hash map from a dialogue branch to its topic list; its scatter table starts at +8.
struct BranchTable3dacb0
{
    bool Contains(BGSDialogueBranch* key) const
    {
        return table.Contains(key);
    }

    void Insert(BGSDialogueBranch* const& key, TopicList3dacb0* const& value)
    {
        table.Insert(key, value);
    }

    std::uint64_t unk00;
    BranchTableCore3dacb0 table;
};
static_assert(0x30 == sizeof(BranchTable3dacb0), "map size");

class TESQuest
{
public:
    // Adds the branch with no topic list to the map of the given kind unless the map already holds it.
    void Function3dacb0(std::int32_t kind, BGSDialogueBranch* branch);

    void* vftable;
    std::uint8_t unk08[0x110];
    // 118
    BranchTable3dacb0 branchedDialogue[2];
    std::uint8_t unk178[0x110];
};

static_assert(offsetof(TESQuest, branchedDialogue) == 0x118, "branch maps at 0x118");
