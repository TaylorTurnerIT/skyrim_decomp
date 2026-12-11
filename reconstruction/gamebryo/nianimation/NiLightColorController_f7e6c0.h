// Source exposure: mixed (CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from pinned-image observations.
// NiLightColorController, NiLightColorController::IsEqual: CRASHLOGGER_PDB(59818@2026.10.24)
// NiObject, NiPoint3InterpController: STANDIN EXE_RTTI
// flags: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// GetAmbient, unk00: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiObject
{
};

class NiPoint3InterpController : public NiObject
{
public:
    bool IsEqual(NiObject* a_object);

    std::uint8_t unk00[0x50];  // 00
};
static_assert(sizeof(NiPoint3InterpController) == 0x50, "NiPoint3InterpController size");

class NiLightColorController : public NiPoint3InterpController
{
public:
    bool IsEqual(NiObject* a_object);  // compared: 0xf7e6c0

    bool GetAmbient() const
    {
        return (flags & 0x1) != 0;
    }

    std::uint16_t flags;  // 50
};
static_assert(offsetof(NiLightColorController, flags) == 0x50, "flags offset");
