// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// 0x3d8610 TESQuest::FindAliasData
// Adapted bodies: none
#include "TESQuest_3d8610.h"

BGSBaseAlias* TESQuest::FindAliasData(std::uint32_t aliasId)
{
    AliasLockGuard3d8610 guard(&aliasLock);
    BGSBaseAlias* result = nullptr;
    std::uint32_t hash;
    HashKeyce2570(&hash, aliasId);
    if (aliasTable.entries) {
        const AliasEntry3d8610* entry = &aliasTable.entries[hash & (aliasTable.capacity - 1)];
        if (entry->next) {
            bool found = false;
            do {
                if (entry->key == aliasId) {
                    result = entry->value;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != aliasTable.sentinel);
        }
    }
    return result;
}
