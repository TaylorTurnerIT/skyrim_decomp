// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-reconstruction.json
// 0xf0db80 NiSkinData::SaveBinary
// Adapted bodies: none
#include "NiSkinData_00f0db80.h"

// Serializes the root skin transform, bone count, weight presence flag, and per-bone skin data.
void NiSkinData::SaveBinary(NiStream& a_stream)
{
    NiObject::SaveBinary(a_stream);
    rootParentToSkin.SaveBinary(a_stream);
    a_stream.oStr->WriteValue(bones);
    bool hasWeights = boneData->boneVertData != nullptr;
    a_stream.oStr->WriteValue(hasWeights);

    for (std::uint32_t i = 0; i < bones; ++i) {
        BoneData& bone = boneData[i];
        bone.skinToBone.SaveBinary(a_stream);
        bone.bound.SaveBinary(a_stream);
        a_stream.oStr->WriteValue(bone.verts);
        if (hasWeights) {
            for (std::uint32_t j = 0; j < bone.verts; ++j) {
                BoneVertData& vertData = bone.boneVertData[j];
                a_stream.oStr->WriteValue(vertData.vert);
                a_stream.oStr->WriteValue(vertData.weight);
            }
        }
    }
}
