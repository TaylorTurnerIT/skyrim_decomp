// Source exposure: mixed (community headers; symbol files; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// MemoryManager: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// AutoMemContext: SYMBOLS(fo4-pdb)
// TlsAlloc: OBSERVED; the kernel32 import
// ThreadTable_fc3e90, Slotfc3e90, slotCount, tlsIndex, slots, usedCount, unk14, owner, record: GUESS(low)
#pragma once

#include "MemoryManager.h"

#include <cstddef>
#include <cstdint>

extern "C" __declspec(dllimport) std::uint32_t __stdcall TlsAlloc();

struct Slotfc3e90
{
    Slotfc3e90() : owner(0), record(nullptr) {}

    static void* operator new[](std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    std::uint32_t owner;   // 00
    void*         record;  // 08
};
static_assert(sizeof(Slotfc3e90) == 0x10, "Slotfc3e90 size");

class ThreadTable_fc3e90
{
public:
    explicit ThreadTable_fc3e90(std::uint32_t a_slotCount);

    std::uint32_t slotCount;  // 00
    std::uint32_t tlsIndex;   // 04
    Slotfc3e90*   slots;      // 08
    std::uint32_t usedCount;  // 10
    std::uint32_t unk14;      // 14
};
static_assert(sizeof(ThreadTable_fc3e90) == 0x18, "ThreadTable_fc3e90 size");
