// Source exposure: mixed (community headers; CrashLogger PDB names; executable RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; TESNPC member names from community headers
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x3c5850 TESNPC::Function3c5850
// Adapted bodies: none
#include "TESNPC_3c5850.h"

void TESNPC::Function3c5850()
{
    BGSHeadPart** list = headParts;
    std::uint8_t count = numHeadParts;
    if (list) {
        FreeHeapBlock(list);
        headParts = nullptr;
        count = 0;
    }
    numHeadParts = count;
}
