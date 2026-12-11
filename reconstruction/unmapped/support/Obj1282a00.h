// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj1282a00, unk08, unk10, callback: GUESS(low) STANDIN; original owner is unknown
// std::function: the toolchain's own <functional>
#pragma once
#include <functional>

// A stand-in of the right size for a callback holder: the real callable type and its parameters are unknown
// (std::function<void()> is a guess); the destructor only needs the function's offset and the object size.
// CrashLogger names some of these addresses as bnet function wrappers around lambdas; the lambdas'
// captures are unknown, so those names are not used.
class Obj1282a00
{
public:
    Obj1282a00();
    virtual ~Obj1282a00() = default;

    void*                 unk08 = nullptr;  // 08
    void*                 unk10 = nullptr;  // 10
    std::function<void()> callback;         // 18
};
static_assert(sizeof(Obj1282a00) == 0x58, "object size");
