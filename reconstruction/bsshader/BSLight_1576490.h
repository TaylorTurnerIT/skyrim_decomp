// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSLight, BSLight::~BSLight, BSLight::Unk_02, BSLight::Unk_03, NiLight, NiAVObject, NiNode, BSGeometry, BSCullingProcess, NiBound, AsNode, AsGeometry, worldBound, flags, children, objectNode: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSLight::AttachCulledChildren, BSLight::AttachGeometry: CRASHLOGGER_PDB(59818@2026.10.24)
// NiLight, NiAVObject, NiNode, BSGeometry, BSCullingProcess, NiBound: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TestBit, CanAttachObject, TestBound, childrenSize, NiAVObject::Unk_00, NiAVObject::Unk_01, NiAVObject::Unk_02, NiAVObject::Unk_04, NiAVObject::Unk_05, NiAVObject::Unk_06, BSCullingProcess::Unk_00, BSCullingProcess::Unk_01, BSCullingProcess::Unk_02, BSCullingProcess::Unk_03, Unk_04, Unk_05, Unk_06, Unk_07, Unk_08, Unk_09, Unk_0A, Unk_0B, Unk_0C, Unk_0D, Unk_0E, Unk_0F, Unk_10, Unk_11, Unk_12, Unk_13, Unk_14, Unk_15, Unk_16, Unk_17, Unk_18, Unk_19, Unk_1A, Unk_1B, unknown00, unknown08, unknown10, unknownF8, unknown110, unknown120, unknown138: GUESS(low)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/f3staging/f3blk_004e0000_o2.cpp:49422 resembles TestBit (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstdint>
#include "declarations/NiRefObject.h"

class BSGeometry;
class NiLight;
class NiNode;

inline bool TestBit(std::uint32_t a_flags, std::uint32_t a_bit)
{
    return ((a_flags >> a_bit) & 1) != 0;
}

struct NiBound
{
    std::uint8_t unknown00[0x10];            // 00
};

class BSCullingProcess
{
public:
    virtual void Unk_00();                   // 00
    virtual void Unk_01();                   // 01
    virtual void Unk_02();                   // 02
    virtual void Unk_03();                   // 03
    virtual void Unk_04();                   // 04
    virtual void Unk_05();                   // 05
    virtual void Unk_06();                   // 06
    virtual void Unk_07();                   // 07
    virtual void Unk_08();                   // 08
    virtual void Unk_09();                   // 09
    virtual void Unk_0A();                   // 0A
    virtual void Unk_0B();                   // 0B
    virtual void Unk_0C();                   // 0C
    virtual void Unk_0D();                   // 0D
    virtual void Unk_0E();                   // 0E
    virtual void Unk_0F();                   // 0F
    virtual void Unk_10();                   // 10
    virtual void Unk_11();                   // 11
    virtual void Unk_12();                   // 12
    virtual void Unk_13();                   // 13
    virtual void Unk_14();                   // 14
    virtual void Unk_15();                   // 15
    virtual void Unk_16();                   // 16
    virtual void Unk_17();                   // 17
    virtual void Unk_18();                   // 18
    virtual void Unk_19();                   // 19
    virtual void Unk_1A();                   // 1A
    virtual void Unk_1B();                   // 1B
    virtual bool TestBound(const NiBound& a_bound);  // 1C (0xE0)
};

class NiAVObject
{
public:
    virtual void Unk_00();                   // 00
    virtual void Unk_01();                   // 01
    virtual void Unk_02();                   // 02
    virtual NiNode* AsNode();                // 03
    virtual void Unk_04();                   // 04
    virtual void Unk_05();                   // 05
    virtual void Unk_06();                   // 06
    virtual BSGeometry* AsGeometry();        // 07

    std::uint8_t unknown08[0xDC];            // 08
    NiBound worldBound;                      // E4
    std::uint32_t flags;                     // F4
    std::uint8_t unknownF8[0x18];            // F8
};
static_assert(sizeof(NiAVObject) == 0x110, "NiAVObject size");

class NiNode : public NiAVObject
{
public:
    std::uint64_t unknown110;                // 110
    NiAVObject** children;                   // 118
    std::uint16_t unknown120;                // 120
    std::uint16_t childrenSize;              // 122
};

class BSLight : public NiRefObject
{
public:
    virtual ~BSLight();                      // 00
    virtual bool Unk_02(NiLight* a_light);   // 02
    virtual bool Unk_03();                   // 03
    void AttachCulledChildren(NiAVObject* a_object, BSCullingProcess* a_culling, bool a_arg3);  // compared: 0x1576490

    void AttachGeometry(BSGeometry* a_geometry);

    bool CanAttachObject(NiAVObject* a_object, bool a_arg3) const
    {
        if (!a_arg3) {
            return true;
        }
        if (TestBit(a_object->flags, 26)) {
            return true;
        }
        if (objectNode) {
            return true;
        }
        return TestBit(a_object->flags, 11);
    }

    std::uint8_t unknown10[0x120];           // 10
    NiAVObject* objectNode;                  // 130
    std::uint8_t unknown138[0x8];            // 138
};
static_assert(sizeof(BSLight) == 0x140, "BSLight size");
