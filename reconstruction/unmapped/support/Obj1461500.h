// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj1461500, Array1461500, Handle1461500, object, deleter, handle, items, first, last, end, unk00, unk18: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// An object pointer with the function that disposes of it.
class Handle1461500
{
public:
    ~Handle1461500()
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
class Array1461500
{
public:
    ~Array1461500()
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
class Obj1461500
{
public:
    ~Obj1461500();

    void*         unk00;        // 00
    Handle1461500 handle;       // 08
    std::uint8_t  unk18[0x78];  // 18
    Array1461500  items;        // 90
};
