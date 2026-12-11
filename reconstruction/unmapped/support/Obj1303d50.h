// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj1303d50, Array1303d50, Handle1303d50, object, deleter, handle, items, first, last, end, unk00, unk18: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// An object pointer with the function that disposes of it.
class Handle1303d50
{
public:
    ~Handle1303d50()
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
class Array1303d50
{
public:
    ~Array1303d50()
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
class Obj1303d50
{
public:
    ~Obj1303d50();

    void*         unk00;        // 00
    Handle1303d50 handle;       // 08
    std::uint8_t  unk18[0x78];  // 18
    Array1303d50  items;        // 90
};
