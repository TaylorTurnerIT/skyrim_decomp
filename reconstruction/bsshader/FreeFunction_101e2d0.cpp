// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x101e2d0 Function101e2d0
// Adapted bodies: none
#include "FreeFunction_101e2d0.h"

#include <intrin.h>

// Atomically increment the counter at offset 0x128, or decrement it when a_decrement is true and it is nonzero.
void Function101e2d0(CounterHolder* a_object, bool a_decrement)
{
    if (!a_decrement) {
        // Atomically increment the shared counter.
        _InterlockedIncrement(reinterpret_cast<long*>(&a_object->unknown128));
    } else if (a_object->unknown128 > 0) {
        // Atomically decrement the shared counter when positive.
        _InterlockedDecrement(reinterpret_cast<long*>(&a_object->unknown128));
    }
}
