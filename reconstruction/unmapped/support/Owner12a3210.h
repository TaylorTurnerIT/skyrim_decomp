// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Owner12a3210, Array12a3210, Element12a3210, DestroyRange12a3210, DestroyObject12a3210, items, first, last, end, unk18, a_first, a_last, a_object: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// A buffer of trivially destroyed items, freed through the shared allocator pair.
class Array12a3210
{
public:
    ~Array12a3210()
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
class Element12a3210
{
public:
    Array12a3210 items;        // 00
    std::uint8_t unk18[0x48];  // 18
};
static_assert(sizeof(Element12a3210) == 0x60, "element size");

// Destroys an object in place unless the pointer is null.
template <class T>
void DestroyObject12a3210(T* a_object)
{
    if (a_object) {
        a_object->~T();
    }
}

// A container whose range destroy does not read the container itself.
class Owner12a3210
{
public:
    void DestroyRange12a3210(Element12a3210* a_first, Element12a3210* a_last);
};
