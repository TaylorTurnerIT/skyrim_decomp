// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiLightColorController, NiLightColorController::Func61_140CEB130: CRASHLOGGER_PDB(59818@2026.10.24)
// NiColor, NiPoint3, NiLight, ambient, diffuse, red, green, blue, x, y, z: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// flags, target: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// GetAmbient, unk00, unk40: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiColor
{
public:
    float red;    // 00
    float green;  // 04
    float blue;   // 08
};
static_assert(sizeof(NiColor) == 0x0C, "NiColor size");

class NiPoint3
{
public:
    float x;  // 00
    float y;  // 04
    float z;  // 08
};
static_assert(sizeof(NiPoint3) == 0x0C, "NiPoint3 size");

class NiLight
{
public:
    std::uint8_t unk00[0x110];  // 00
    NiColor      ambient;       // 110
    NiColor      diffuse;       // 11C
};
static_assert(offsetof(NiLight, ambient) == 0x110, "ambient offset");
static_assert(offsetof(NiLight, diffuse) == 0x11C, "diffuse offset");

class NiLightColorController
{
public:
    void Func61_140CEB130(NiPoint3& a_value);  // compared: 0xf7eaf0

    bool GetAmbient() const
    {
        return (flags & 0x1) != 0;
    }

    std::uint8_t  unk00[0x38];  // 00
    NiLight*      target;       // 38
    std::uint8_t  unk40[0x10];  // 40
    std::uint16_t flags;        // 50
};
static_assert(offsetof(NiLightColorController, target) == 0x38, "target offset");
static_assert(offsetof(NiLightColorController, flags) == 0x50, "flags offset");
