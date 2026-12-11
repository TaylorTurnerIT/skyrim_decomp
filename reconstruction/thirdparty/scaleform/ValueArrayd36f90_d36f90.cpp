// Source exposure: mixed (the pinned image listing, CrashLogger PDB names).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// 0xd36f90 ValueArrayd36f90::Resize
// Adapted bodies: none
#include "ValueArrayd36f90_d36f90.h"

void ValueArrayd36f90::Resize(const void* heapOwner, std::uint64_t newSize)
{
    const std::uint64_t oldSize = size;
    if (newSize < oldSize) {
        DestructBackwardd36f90(data + newSize, oldSize - newSize);
        if (newSize < (capacity >> 1)) {
            Reserve(heapOwner, newSize);
        }
    } else if (newSize >= capacity) {
        Reserve(heapOwner, newSize + (newSize >> 2));
    }
    size = newSize;
}
