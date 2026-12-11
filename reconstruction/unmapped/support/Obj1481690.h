// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj1481690, Array1481690, Handle1481690, object, deleter, handle, items, first, last, end, unk00, unk18: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// An object pointer with the function that disposes of it.
class Handle1481690
{
public:
    ~Handle1481690()
    {
        if (deleter) {
            deleter(object);
        }
        object = nullptr;
    }

    void* object;              // 00
    void (*deleter)(void*);    // 08
};

// A buffer of trivially destroyed items, freed through the shared allocator pair.
class Array1481690
{
public:
    ~Array1481690()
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

// An object holding a disposable handle and a buffer; the fields between them are unknown.
class Obj1481690
{
public:
    ~Obj1481690();

    void*         unk00;        // 00
    Handle1481690 handle;       // 08
    std::uint8_t  unk18[0xc0];  // 18
    Array1481690  items;        // d8
};
