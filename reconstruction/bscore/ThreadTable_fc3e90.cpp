// Source exposure: mixed (community headers; symbol files; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xfc3e90 ThreadTable_fc3e90::ThreadTable_fc3e90
// CI hash: 0xfc3e90 ??0ThreadTable_fc3e90@@QEAA@I@Z
// Adapted bodies: none
#include "ThreadTable_fc3e90.h"

#include "AutoMemContext.h"

ThreadTable_fc3e90::ThreadTable_fc3e90(std::uint32_t a_slotCount)
{
    AutoMemContext context(4);
    usedCount = 0;
    slotCount = a_slotCount;
    slots = new Slotfc3e90[a_slotCount];
    tlsIndex = TlsAlloc();
}
