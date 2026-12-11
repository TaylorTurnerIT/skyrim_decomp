// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiDirectionalLight, NiDirectionalLight::CreateClone, worldDir, effectColor: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight, NiObject, NiPoint3, NiColor, NiCloningProcess, MemoryManager, Allocate, x, y, z, red, green, blue: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// a_cloning, a_size: COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// Instance: SYMBOLS(fo4-pdb)
// CopyMembers, unk10, a_dest: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiObject.h"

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

class NiLight : public NiObject
{
public:
    NiLight();
    void CopyMembers(NiLight* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unk10[0x130];  // 10
};
static_assert(sizeof(NiLight) == 0x140, "NiLight size");

class NiDirectionalLight : public NiLight
{
public:
    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    NiDirectionalLight() :
        NiLight(),
        effectColor()
    {
        worldDir.x = 1.0f;
        worldDir.y = 0.0f;
        worldDir.z = 0.0f;
    }

    void CopyMembers(NiDirectionalLight* a_dest, NiCloningProcess& a_cloning)
    {
        NiLight::CopyMembers(a_dest, a_cloning);
        a_dest->worldDir.x = worldDir.x;
        a_dest->worldDir.y = worldDir.y;
        a_dest->worldDir.z = worldDir.z;
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0xf042e0

    NiPoint3 worldDir;     // 140
    NiColor  effectColor;  // 14C
};
static_assert(offsetof(NiDirectionalLight, worldDir) == 0x140, "worldDir offset");
static_assert(offsetof(NiDirectionalLight, effectColor) == 0x14C, "effectColor offset");
static_assert(sizeof(NiDirectionalLight) == 0x158, "NiDirectionalLight size");
