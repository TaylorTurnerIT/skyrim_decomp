// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Base form: shared header gamebryo/nimain/NiAVObject_f09600.h for NiAVObject and NiCloningProcess.
// BSGeometry, BSGeometry::ProcessClone, NiSkinInstance, BSShaderProperty, SetupGeometry, skinInstance: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// shaderProperty: CRASHLOGGER_PDB(59818@2026.10.24)
// Slot25, Slot26, unknown110, unknown138: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

#include "gamebryo/nimain/NiAVObject_f09600.h"
#include "gamebryo/nimain/NiPointer_ef9cc0.h"

class BSGeometry;

class NiSkinInstance : public NiObject
{
};

class BSShaderProperty : public NiObject
{
public:
    virtual void Slot25();                                // 25
    virtual void Slot26();                                // 26
    virtual bool SetupGeometry(BSGeometry* a_geometry);   // 27 (0x138)
};

class BSGeometry : public NiAVObject
{
public:
    void ProcessClone(NiCloningProcess& a_cloning) override;  // compared: 0xefc9f0  // 1D

    std::uint8_t                unknown110[0x18];  // 110
    NiPointer<BSShaderProperty> shaderProperty;    // 128
    NiPointer<NiSkinInstance>   skinInstance;      // 130
    std::uint8_t                unknown138[0x20];  // 138
};
static_assert(offsetof(BSGeometry, shaderProperty) == 0x128, "BSGeometry shaderProperty offset");
static_assert(offsetof(BSGeometry, skinInstance) == 0x130, "BSGeometry skinInstance offset");
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");
