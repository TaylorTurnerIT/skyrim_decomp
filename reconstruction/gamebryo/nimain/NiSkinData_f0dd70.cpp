// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast.json
// 0xf0dd70 NiSkinData::IsEqual
// Adapted bodies: none
#include "NiSkinData_f0dd70.h"

// Compare root transform, bone transforms, bounds, and per-bone vertex weights against another NiObject.
bool NiSkinData::IsEqual(NiObject* a_object)
{
    if (!NiObject::IsEqual(a_object)) {
        return false;
    }

    auto* other = static_cast<NiSkinData*>(a_object);
    if (rootParentToSkin != other->rootParentToSkin) {
        return false;
    }
    if (bones != other->bones) {
        return false;
    }

    for (std::uint32_t i = 0; i < bones; ++i) {
        const BoneData& lhs = boneData[i];
        const BoneData& rhs = other->boneData[i];
        if (lhs.skinToBone != rhs.skinToBone) {
            return false;
        }
        if (lhs.bound.center.x != rhs.bound.center.x ||
            lhs.bound.center.y != rhs.bound.center.y ||
            lhs.bound.center.z != rhs.bound.center.z ||
            lhs.bound.radius != rhs.bound.radius) {
            return false;
        }
        if (lhs.verts != rhs.verts) {
            return false;
        }
        for (std::uint32_t j = 0; j < lhs.verts; ++j) {
            const BoneVertData& lhsVert = lhs.boneVertData[j];
            const BoneVertData& rhsVert = rhs.boneVertData[j];
            if (lhsVert.vert != rhsVert.vert ||
                lhsVert.weight != rhsVert.weight) {
                return false;
            }
        }
    }

    return true;
}
