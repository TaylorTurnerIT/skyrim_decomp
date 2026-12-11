// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj130ca20, Array130ca20, Handle130ca20, object, deleter, handle, items, first, last, end, unk00, unk18: GUESS(low) STANDIN; original owner is unknown
#pragma once
#include <cstdint>

#include "Allocator3356368.h"

// An object pointer with the function that disposes of it.
class Handle130ca20
{
public:
    ~Handle130ca20()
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
class Array130ca20
{
public:
    ~Array130ca20()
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
class Obj130ca20
{
public:
    ~Obj130ca20();

    void*         unk00;        // 00
    Handle130ca20 handle;       // 08
    std::uint8_t  unk18[0x68];  // 18
    Array130ca20  items;        // 80
};
