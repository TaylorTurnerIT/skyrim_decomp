// Source exposure: mixed (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0xfc3450 Functionfc3450
// CI hash: 0xfc3450 ?Functionfc3450@@YAXPEAUTaskManagerfc3450@@@Z
// Adapted bodies: none
#include "FreeFunction_fc3450.h"

void Functionfc3450(TaskManagerfc3450* a_manager)
{
    for (std::uint32_t i = 0; i < a_manager->threadCount; ++i) {
        SetEvent(a_manager->threads[i]->event);
    }
}
