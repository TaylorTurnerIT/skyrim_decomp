// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiSkinData, NiObject: EXE_RTTI
// NiSkinData::IsEqual, NiSkinData::BoneData, NiSkinData::BoneVertData, rootParentToSkin, boneData, bones, skinToBone, bound, boneVertData, verts, vert, weight, NiObject::IsEqual, NiTransform, NiBound, NiPoint3, center, radius, x, y, z: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// unknown00, unknown08, unknown10, unknown52, unknown5C: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiObject
{
public:
    virtual ~NiObject();
    virtual bool IsEqual(NiObject* a_object);

    std::uint8_t unknown08[0x8];  // 08
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

struct NiPoint3
{
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

struct NiBound
{
    NiPoint3 center;  // 00
    float    radius;  // 0C
};
static_assert(sizeof(NiBound) == 0x10, "NiBound size");

struct NiTransform
{
    bool operator!=(const NiTransform& a_rhs) const;

    std::uint8_t unknown00[0x34];  // 00
};
static_assert(sizeof(NiTransform) == 0x34, "NiTransform size");

class NiSkinData : public NiObject
{
public:
    struct BoneVertData
    {
        std::uint16_t vert;    // 00
        float         weight;  // 04
    };
    static_assert(sizeof(BoneVertData) == 0x8, "BoneVertData size");

    struct BoneData
    {
        NiTransform   skinToBone;     // 00
        NiBound       bound;          // 34
        BoneVertData* boneVertData;   // 48
        std::uint16_t verts;          // 50
        std::uint8_t  unknown52[0x6]; // 52
    };
    static_assert(sizeof(BoneData) == 0x58, "BoneData size");

    bool IsEqual(NiObject* a_object) override;  // 1C; compared: 0xf0dd70

    std::uint8_t  unknown10[0x8];    // 10
    NiTransform   rootParentToSkin;  // 18
    BoneData*     boneData;          // 50
    std::uint32_t bones;             // 58
    std::uint32_t unknown5C;         // 5C
};
static_assert(sizeof(NiSkinData) == 0x60, "NiSkinData size");
