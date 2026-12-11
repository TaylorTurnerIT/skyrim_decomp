// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xee3f50 NiStream::Functionee3f50
// Adapted bodies: none
#include "NiStream_ee3f50.h"

void NiStream::Functionee3f50()
{
    EnterCriticalSection(&g_streamLock331c580);
    Functionee9c10(&topObjects);

    for (std::uint32_t i = 0; i < fixedStrings.freeIdx; ++i) {
        fixedStrings.data[i] = BSFixedString(nullptr);
    }
    fixedStrings.freeIdx = 0;
    fixedStrings.size = 0;

    for (std::uint32_t i = 0; i < objectSizes.freeIdx; ++i) {
        objectSizes.data[i] = 0;
    }
    objectSizes.freeIdx = 0;
    objectSizes.size = 0;
    LeaveCriticalSection(&g_streamLock331c580);
}
