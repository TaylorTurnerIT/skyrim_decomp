// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj12901d0, Target12901d0, Text12901d0, LockTarget12901d0, a_owner: GUESS(low) STANDIN; original owner is unknown
// std::shared_ptr: the toolchain's own <memory>
#pragma once
#include <memory>

#include "EmptyText1b58020.h"

class Target12901d0
{
public:
    const char* Text12901d0() const;
};

// An object that reaches its target through a shared pointer it locks on demand.
class Obj12901d0
{
public:
    const char* Text12901d0() const;
};

// Separate function at its own address: the owner's target, or an empty pointer once it is gone.
std::shared_ptr<Target12901d0> LockTarget12901d0(const Obj12901d0& a_owner);
