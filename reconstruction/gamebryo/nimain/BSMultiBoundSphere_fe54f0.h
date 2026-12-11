// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the class layout follows the
// accepted BSMultiBoundSphere_fe54d0 unit.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSMultiBoundSphere, NiPoint3: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiBound, center, radius, GetType: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// offsets 0x18 and 0x24: OBSERVED; read from the listing
// Functionfe54f0: GUESS(low); the sphere-overlap test this address performs
// unknown08, unknown10: GUESS(low); storage this unit does not read
// The class is a stand-in without its bases; the two virtual slots it declares are not the image's slot numbers.
#pragma once

#include <cstdint>

struct NiPoint3
{
    float x;  // 0
    float y;  // 4
    float z;  // 8
};
static_assert(sizeof(NiPoint3) == 0xc, "NiPoint3 size");

struct NiBound
{
    NiPoint3 center;  // 0
    float    radius;  // C
};
static_assert(sizeof(NiBound) == 0x10, "NiBound size");

class BSMultiBoundSphere
{
public:
    virtual std::uint32_t GetType() const;

    int Functionfe54f0(const NiBound& a_bound) const;

    std::uint64_t unknown08;  // 08
    std::uint64_t unknown10;  // 10
    NiPoint3      center;     // 18
    float         radius;     // 24
};
static_assert(sizeof(BSMultiBoundSphere) == 0x28, "BSMultiBoundSphere size");
