// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj128fc90, Target128fc90, Text128fc90, LockTarget128fc90, a_owner: GUESS(low) STANDIN; original owner is unknown
// std::shared_ptr: the toolchain's own <memory>
#pragma once
#include <memory>

#include "EmptyText1b58020.h"

class Target128fc90
{
public:
    const char* Text128fc90() const;
};

// An object that reaches its target through a shared pointer it locks on demand.
class Obj128fc90
{
public:
    const char* Text128fc90() const;
};

// Separate function at its own address: the owner's target, or an empty pointer once it is gone.
std::shared_ptr<Target128fc90> LockTarget128fc90(const Obj128fc90& a_owner);
