// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiLightColorController, NiLightColorController::CreateClone: CRASHLOGGER_PDB(59818@2026.10.24)
// NiPoint3InterpController: STANDIN EXE_RTTI
// NiObject, NiCloningProcess, MemoryManager, Allocate: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Instance: SYMBOLS(fo4-pdb)
// flags: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// CopyMembers, unk10, a_dest, a_cloning, a_size: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiObject.h"

class NiPoint3InterpController : public NiObject
{
public:
    NiPoint3InterpController();
    void CopyMembers(NiPoint3InterpController* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unk10[0x40];  // 10
};
static_assert(sizeof(NiPoint3InterpController) == 0x50, "NiPoint3InterpController size");

class NiLightColorController : public NiPoint3InterpController
{
public:
    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    NiLightColorController() : NiPoint3InterpController()
    {
        flags = 0;
    }

    void CopyMembers(NiLightColorController* a_dest, NiCloningProcess& a_cloning)
    {
        NiPoint3InterpController::CopyMembers(a_dest, a_cloning);
        a_dest->flags = flags;
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0xf7e4c0

    std::uint16_t flags;  // 50
};
static_assert(sizeof(NiLightColorController) == 0x58, "NiLightColorController size");
