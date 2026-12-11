// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: CC0-1.0
// 0xee4480 NiStream::Functionee4480
// Adapted bodies: none
#include "NiStream_ee4480.h"

#include <intrin.h>

std::uint32_t NiStream::Functionee4480(NiStreamProgress* a_progress)
{
    if (state == 1 || state == 2) {
        if (g_pendingCount20cedd0 > 0) {
            if (WaitForSingleObject(g_semaphore20cedd8, kWaitInfinite) != kWaitTimeout) {
                // The shared pending counter is decremented with a locked instruction.
                _InterlockedDecrement(&g_pendingCount20cedd0);
            }
            delete worker;
            worker = nullptr;
            state = 0;
        }
    }
    if (a_progress) {
        if (state == 1 || state == 4) {
            if (loadedCount == kLoadedCountUnset) {
                a_progress->loadFraction = 0.0f;
                a_progress->linkFraction = 0.0f;
            } else {
                const std::uint32_t total = objects.capacity;
                a_progress->loadFraction = static_cast<float>(loadedCount) / static_cast<float>(total);
                a_progress->linkFraction = static_cast<float>(postCount + linkedCount) / static_cast<float>(total * 2);
            }
        }
    }
    return state;
}
