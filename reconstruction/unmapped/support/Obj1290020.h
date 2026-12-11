// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj1290020, Target1290020, Text1290020, LockTarget1290020, a_owner: GUESS(low) STANDIN; original owner is unknown
// std::shared_ptr: the toolchain's own <memory>
#pragma once
#include <memory>

#include "EmptyText1b58020.h"

class Target1290020
{
public:
    const char* Text1290020() const;
};

// An object that reaches its target through a shared pointer it locks on demand.
class Obj1290020
{
public:
    const char* Text1290020() const;
};

// Separate function at its own address: the owner's target, or an empty pointer once it is gone.
std::shared_ptr<Target1290020> LockTarget1290020(const Obj1290020& a_owner);
