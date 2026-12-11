// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj128fa50, Target128fa50, Text128fa50, LockTarget128fa50, a_owner: GUESS(low) STANDIN; original owner is unknown
// std::shared_ptr: the toolchain's own <memory>
#pragma once
#include <memory>

#include "EmptyText1b58020.h"

class Target128fa50
{
public:
    const char* Text128fa50() const;
};

// An object that reaches its target through a shared pointer it locks on demand.
class Obj128fa50
{
public:
    const char* Text128fa50() const;
};

// Separate function at its own address: the owner's target, or an empty pointer once it is gone.
std::shared_ptr<Target128fa50> LockTarget128fa50(const Obj128fa50& a_owner);
