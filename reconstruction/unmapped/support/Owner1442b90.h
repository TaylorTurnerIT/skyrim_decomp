// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Owner1442b90, Array1442b90, Element1442b90, DestroyRange1442b90, DestroyObject1442b90, items, first, last, end, unk18, a_first, a_last, a_object: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// A buffer of trivially destroyed items, freed through the shared allocator pair.
class Array1442b90
{
public:
    ~Array1442b90()
    {
        if (first) {
            if (g_allocator3356368.acquire && g_allocator3356368.release) {
                g_allocator3356368.release(first);
            }
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }

    void* first;  // 00
    void* last;   // 08
    void* end;    // 10
};

// An element that starts with a buffer; the rest of its fields are unknown.
class Element1442b90
{
public:
    Array1442b90 items;        // 00
    std::uint8_t unk18[0x58];  // 18
};
static_assert(sizeof(Element1442b90) == 0x70, "element size");

// Destroys an object in place unless the pointer is null.
template <class T>
void DestroyObject1442b90(T* a_object)
{
    if (a_object) {
        a_object->~T();
    }
}

// A container whose range destroy does not read the container itself.
class Owner1442b90
{
public:
    void DestroyRange1442b90(Element1442b90* a_first, Element1442b90* a_last);
};
