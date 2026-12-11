// Source exposure: mixed (community declarations; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiPointLight, NiPointLight::CreateClone, NiLight, NiObject, NiCloningProcess, MemoryManager, Allocate, constAttenuation, linearAttenuation, quadraticAttenuation, a_cloning, a_size: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Instance: SYMBOLS(fo4-pdb)
// CopyMembers, unk10, a_dest: GUESS(low)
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

class NiPointLight : public NiLight
{
public:
    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    NiPointLight() :
        NiLight(),
        constAttenuation(0.0f),
        linearAttenuation(1.0f),
        quadraticAttenuation(0.0f)
    {}

    void CopyMembers(NiPointLight* a_dest, NiCloningProcess& a_cloning)
    {
        NiLight::CopyMembers(a_dest, a_cloning);
        a_dest->constAttenuation = constAttenuation;
        a_dest->linearAttenuation = linearAttenuation;
        a_dest->quadraticAttenuation = quadraticAttenuation;
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0xefe090

    float constAttenuation;      // 140
    float linearAttenuation;     // 144
    float quadraticAttenuation;  // 148
};
static_assert(offsetof(NiPointLight, constAttenuation) == 0x140, "constAttenuation offset");
static_assert(offsetof(NiPointLight, linearAttenuation) == 0x144, "linearAttenuation offset");
static_assert(offsetof(NiPointLight, quadraticAttenuation) == 0x148, "quadraticAttenuation offset");
static_assert(sizeof(NiPointLight) == 0x150, "NiPointLight size");
