// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xff5d10 BSSubIndexTriShape::CreateClone
// Adapted bodies: none
#include "BSSubIndexTriShape_ff5d10.h"

// Allocate a cloned BSSubIndexTriShape, copy base BSTriShape members, and deep-copy segment metadata.
// Prototype differs from CrashLogger PDB's single-argument BSMeshLODTriShape* hint: this is the
// virtual NiObject::CreateClone(NiCloningProcess&) override, forwarding a_cloning to BSTriShape::CopyMembers.
NiObject* BSSubIndexTriShape::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(kCloneContext);
    auto* clone = new BSSubIndexTriShape();
    BSTriShape::CopyMembers(clone, a_cloning);

    if (clone->segmentData != nullptr) {
        delete[] clone->segmentData;
    }

    if (segmentData != nullptr) {
        clone->numSegments = numSegments;
        clone->unk170 = unk170;
        clone->segmentData = new SegmentData[numSegments];
        clone->unkSegCount = unkSegCount;
        for (std::uint32_t i = 0; i < numSegments; ++i) {
            clone->segmentData[i] = segmentData[i];
        }
    } else {
        clone->segmentData = nullptr;
        clone->numSegments = 0;
    }

    return clone;
}
