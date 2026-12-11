// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Obj12750d0, Base12750d0, Assign12750d0, a_source: GUESS(low) STANDIN; original owner is unknown
#pragma once

class Base12750d0
{
public:
    Base12750d0();
    virtual ~Base12750d0();
};

// A guess: the base constructor runs first, then a member function receives the argument. Both are separate
// functions at their own addresses, declared here and defined in units not yet written. This constructor
// writes no field itself, so the fields (and the class size) are unknown and none are declared.
// CrashLogger gives this address the name of an unrelated user-interface class: the linker folded
// identical code onto one address, so that name and its size do not describe this object.
class Obj12750d0 : public Base12750d0
{
public:
    explicit Obj12750d0(void* a_source);

    void Assign12750d0(void* a_source);
};
