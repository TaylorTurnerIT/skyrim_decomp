// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj12902f0, Target12902f0, Text12902f0, LockTarget12902f0, a_owner: GUESS(low) STANDIN; original owner is unknown
// std::shared_ptr: the toolchain's own <memory>
#pragma once
#include <memory>

#include "EmptyText1b58020.h"

class Target12902f0
{
public:
    const char* Text12902f0() const;
};

// An object that reaches its target through a shared pointer it locks on demand.
class Obj12902f0
{
public:
    const char* Text12902f0() const;
};

// Separate function at its own address: the owner's target, or an empty pointer once it is gone.
std::shared_ptr<Target12902f0> LockTarget12902f0(const Obj12902f0& a_owner);
