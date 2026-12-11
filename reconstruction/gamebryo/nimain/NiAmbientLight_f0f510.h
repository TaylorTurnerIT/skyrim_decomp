// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiAmbientLight, NiAmbientLight::CreateClone: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight, NiObject, NiCloningProcess, MemoryManager, Allocate, a_cloning: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Instance: SYMBOLS(fo4-pdb)
// CopyMembers, unk10, a_dest, a_size: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiObject.h"

class NiLight : public NiObject
{
public:
    NiLight();
    void CopyMembers(NiLight* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unk10[0x130];  // 10
};
static_assert(sizeof(NiLight) == 0x140, "NiLight size");

class NiAmbientLight : public NiLight
{
public:
    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    NiAmbientLight() :
        NiLight()
    {}

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0xf0f510
};
static_assert(sizeof(NiAmbientLight) == 0x140, "NiAmbientLight size");
