// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj125d050, Base125d050, Assign125d050, a_source: GUESS(low) STANDIN; original owner is unknown
#pragma once

class Base125d050
{
public:
    Base125d050();
    virtual ~Base125d050();
};

// A guess: the base constructor runs first, then a member function receives the argument. Both are separate
// functions at their own addresses, declared here and defined in units not yet written. This constructor
// writes no field itself, so the fields (and the class size) are unknown and none are declared.
// CrashLogger gives this address the name of an unrelated user-interface class: the linker folded
// identical code onto one address, so that name and its size do not describe this object.
class Obj125d050 : public Base125d050
{
public:
    explicit Obj125d050(void* a_source);

    void Assign125d050(void* a_source);
};
