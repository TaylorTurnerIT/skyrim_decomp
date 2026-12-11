// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiLight, NiAVObject, NiColor, ambient, diffuse, radius, fade, red, green, blue, unk138: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiLight::ctor: CRASHLOGGER_PDB(59818@2026.10.24)
// unk08: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiColor
{
public:
    NiColor() :
        red(0.0f),
        green(0.0f),
        blue(0.0f)
    {}

    NiColor(float a_red, float a_green, float a_blue) :
        red(a_red),
        green(a_green),
        blue(a_blue)
    {}

    float red;    // 00
    float green;  // 04
    float blue;   // 08
};
static_assert(sizeof(NiColor) == 0x0C, "NiColor size");

class NiAVObject
{
public:
    NiAVObject();
    virtual ~NiAVObject();

    std::uint8_t unk08[0x108];  // 08
};
static_assert(sizeof(NiAVObject) == 0x110, "NiAVObject size");

class NiLight : public NiAVObject
{
public:
    NiLight();  // compared: 0xeed140

    NiColor       ambient;  // 110
    NiColor       diffuse;  // 11C
    NiColor       radius;   // 128
    float         fade;     // 134
    std::uint64_t unk138;   // 138
};
static_assert(offsetof(NiLight, ambient) == 0x110, "ambient offset");
static_assert(offsetof(NiLight, diffuse) == 0x11C, "diffuse offset");
static_assert(offsetof(NiLight, radius) == 0x128, "radius offset");
static_assert(offsetof(NiLight, fade) == 0x134, "fade offset");
static_assert(sizeof(NiLight) == 0x140, "NiLight size");
