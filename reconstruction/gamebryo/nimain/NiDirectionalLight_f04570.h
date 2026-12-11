// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiDirectionalLight, NiDirectionalLight::NiDirectionalLight, worldDir, effectColor: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight, NiPoint3, NiColor, x, y, z, red, green, blue: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// unk08: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiPoint3
{
public:
    float x;  // 00
    float y;  // 04
    float z;  // 08
};
static_assert(sizeof(NiPoint3) == 0x0C, "NiPoint3 size");

class NiColor
{
public:
    NiColor() :
        red(0.0f),
        green(0.0f),
        blue(0.0f)
    {}

    float red;    // 00
    float green;  // 04
    float blue;   // 08
};
static_assert(sizeof(NiColor) == 0x0C, "NiColor size");

class NiLight
{
public:
    NiLight();
    virtual ~NiLight();

    std::uint8_t unk08[0x138];  // 08
};
static_assert(sizeof(NiLight) == 0x140, "NiLight size");

class NiDirectionalLight : public NiLight
{
public:
    NiDirectionalLight();  // compared: 0xf04570

    NiPoint3 worldDir;     // 140
    NiColor  effectColor;  // 14C
};
static_assert(offsetof(NiDirectionalLight, worldDir) == 0x140, "worldDir offset");
static_assert(offsetof(NiDirectionalLight, effectColor) == 0x14C, "effectColor offset");
static_assert(sizeof(NiDirectionalLight) == 0x158, "NiDirectionalLight size");
