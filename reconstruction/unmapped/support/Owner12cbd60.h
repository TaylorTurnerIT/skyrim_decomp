// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Owner12cbd60, Array12cbd60, Element12cbd60, DestroyRange12cbd60, DestroyObject12cbd60, items, first, last, end, unk18, a_first, a_last, a_object: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// A buffer of trivially destroyed items, freed through the shared allocator pair.
class Array12cbd60
{
public:
    ~Array12cbd60()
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
class Element12cbd60
{
public:
    Array12cbd60 items;        // 00
    std::uint8_t unk18[0x30];  // 18
};
static_assert(sizeof(Element12cbd60) == 0x48, "element size");

// Destroys an object in place unless the pointer is null.
template <class T>
void DestroyObject12cbd60(T* a_object)
{
    if (a_object) {
        a_object->~T();
    }
}

// A container whose range destroy does not read the container itself.
class Owner12cbd60
{
public:
    void DestroyRange12cbd60(Element12cbd60* a_first, Element12cbd60* a_last);
};
