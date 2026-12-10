// Source exposure: mixed (community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xce11f0 BSScrapArrayAllocator::Deallocate
// CI hash: 0xce11f0 ?Deallocate@BSScrapArrayAllocator@@QEAAXXZ
// Adapted bodies: none
#include "BSScrapArrayAllocator.h"

// Returns the buffer to its scrap heap, if there is one, and empties the allocator.
void BSScrapArrayAllocator::Deallocate()
{
    if (_data) {
        _allocator->Deallocate(_data);
        _data = nullptr;
        _allocator = nullptr;
    }
    _capacity = 0;
}
