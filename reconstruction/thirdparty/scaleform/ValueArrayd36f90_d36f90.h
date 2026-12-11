// Source exposure: mixed (the pinned image listing, CrashLogger PDB names).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: CC0-1.0
// ValueArrayd36f90, ValueArrayd36f90::Resize, ValueArrayd36f90::Reserve, ValueArrayd36f90::data, ValueArrayd36f90::size, ValueArrayd36f90::capacity, GASValue::unk00, DestructBackwardd36f90: GUESS(low)
// GASValue, GASValue::~GASValue: CRASHLOGGER_PDB(59818@2026.10.24)
#pragma once

#include <cstddef>
#include <cstdint>


struct GASValue
{
    // Releases what the value holds (out of line). This function touches no field of the value.
    ~GASValue();

    // The layout is not modelled: this unit only destroys values through the out-of-line
    // destructor and touches no field; the size is the element stride of the array.
    std::uint64_t unk00[4];
};
static_assert(0x20 == sizeof(GASValue), "element size");

// Destroys a run of elements from the last one back to the first.
inline void DestructBackwardd36f90(GASValue* first, std::uint64_t count)
{
    GASValue* element = first + count - 1;
    for (std::uint64_t i = 0; i < count; ++i, --element) {
        element->~GASValue();
    }
}

// A growable array of script values: storage pointer, element count and capacity.
struct ValueArrayd36f90
{
    // Reallocates the storage for the given capacity (out of line).
    void Reserve(const void* heapOwner, std::uint64_t newCapacity);

    // Sets the element count, destroying the removed elements and adjusting the capacity.
    void Resize(const void* heapOwner, std::uint64_t newSize);

    GASValue* data;
    std::uint64_t size;
    std::uint64_t capacity;
};
