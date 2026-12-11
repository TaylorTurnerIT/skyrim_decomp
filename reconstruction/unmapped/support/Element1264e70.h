// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Array1264e70, Element1264e70, DestroyRange1264e70, DestroyObject1264e70, items, first, last, end, unk18, a_first, a_last, a_object: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// A buffer of trivially destroyed items, freed through the shared allocator pair.
class Array1264e70
{
public:
    ~Array1264e70()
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
class Element1264e70
{
public:
    Array1264e70 items;        // 00
    std::uint8_t unk18[0x30];  // 18
};
static_assert(sizeof(Element1264e70) == 0x48, "element size");

// Destroys an object in place unless the pointer is null.
template <class T>
void DestroyObject1264e70(T* a_object)
{
    if (a_object) {
        a_object->~T();
    }
}

void DestroyRange1264e70(Element1264e70* a_first, Element1264e70* a_last);
