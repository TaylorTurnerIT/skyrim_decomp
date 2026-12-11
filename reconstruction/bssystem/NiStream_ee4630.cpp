// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: CC0-1.0
// 0xee4630 NiStream::Functionee4630
// Adapted bodies: none
#include "NiStream_ee4630.h"

#include <intrin.h>

bool NiStream::Functionee4630()
{
    if (state == 4) {
        Functioneaffc0(worker);
        state = 1;
    }
    if (state == 1 || state == 2) {
        if (WaitForSingleObject(g_semaphore20cedd8, kWaitInfinite) != kWaitTimeout) {
            // The shared pending counter is decremented with a locked instruction.
            _InterlockedDecrement(&g_pendingCount20cedd0);
        }
        delete worker;
        worker = nullptr;
        state = 0;
    }
    return loadResult;
}
