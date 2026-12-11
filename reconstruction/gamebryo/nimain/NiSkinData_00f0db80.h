// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiSkinData, NiSkinData::BoneData, NiSkinData::BoneVertData, NiSkinData::SaveBinary, NiObject, NiTransform, NiBound, NiStream, rootParentToSkin, boneData, bones, skinToBone, bound, boneVertData, verts, vert, weight: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// unknown10: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

#include "gamebryo/nimain/NiObject.h"
#include "gamebryo/nimain/NiStream_f06bd0.h"
#include "gamebryo/nimain/NiTransform_f09600.h"

class NiSkinData : public NiObject
{
public:
    struct BoneVertData
    {
        std::uint16_t vert;    // 00
        float         weight;  // 04
    };
    static_assert(sizeof(BoneVertData) == 0x08, "BoneVertData size");

    struct BoneData
    {
        NiTransform   skinToBone;    // 00
        NiBound       bound;         // 34
        BoneVertData* boneVertData;  // 48
        std::uint16_t verts;         // 50
    };
    static_assert(sizeof(BoneData) == 0x58, "BoneData size");

    ~NiSkinData() override;                        // 00
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xf0db80

    std::uint8_t  unknown10[0x08];   // 10
    NiTransform   rootParentToSkin;  // 18
    BoneData*     boneData;          // 50
    std::uint32_t bones;             // 58
};
static_assert(sizeof(NiSkinData) == 0x60, "NiSkinData size");
static_assert(offsetof(NiSkinData, boneData) == 0x50, "NiSkinData boneData offset");
