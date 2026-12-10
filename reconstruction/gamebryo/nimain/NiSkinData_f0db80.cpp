// Source exposure: mixed (community declarations and pinned-image analysis).
// Code origin: original reconstruction from pinned-image analysis.
// Adapted bodies: none
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-reconstruction.json
// 0xf0e090 NiSkinData::BoneData::Functionf0e090
// 0xf0e350 NiSkinData::Functionf0e350
// 0xf0e540 NiSkinData::Functionf0e540
// 0xf0e720 NiSkinData::Functionf0e720

#include "NiSkinData_f0db80.h"

// qsort comes from the C runtime header that <algorithm> includes.
#include <algorithm>

// Sorts and merges duplicate vertex weights in a single bone's weight array.
void NiSkinData::BoneData::Functionf0e090()
{
    qsort(boneVertData, verts, sizeof(BoneVertData), CompareBoneVertData);

    std::uint32_t uniqueCount = 1;
    for (std::uint32_t v = 1; v < verts; ++v) {
        if (boneVertData[v - 1].vert != boneVertData[v].vert) {
            ++uniqueCount;
        }
    }

    if (uniqueCount != verts) {
        BoneVertData* newVerts = new BoneVertData[uniqueCount];
        std::uint32_t src = 0;
        for (std::uint32_t dst = 0; dst < uniqueCount; ++dst) {
            const BoneVertData* const curPtr = boneVertData;
            const std::uint16_t vert = curPtr[src].vert;
            float weight = 0.0f;
            const std::uint32_t total = verts;
            do {
                weight += curPtr[src].weight;
                ++src;
            } while (src < total && curPtr[src].vert == vert);
            newVerts[dst].vert = vert;
            newVerts[dst].weight = weight;
        }
        BoneVertData::operator delete[](boneVertData);
        boneVertData = newVerts;
        verts = static_cast<std::uint16_t>(uniqueCount);
    }
}

// Sorts and merges duplicate vertex weights in each bone's weight array.
void NiSkinData::Functionf0e540()
{
    for (std::uint32_t i = 0; i < bones; ++i) {
        boneData[i].Functionf0e090();
    }
}

// Filters and remaps bone vertex indices through a_vertexMap, returning false if any bone becomes empty.
bool NiSkinData::Functionf0e350(const std::int32_t* a_vertexMap)
{
    bool allNonEmpty = true;
    for (std::uint32_t i = 0; i < bones; ++i) {
        std::uint32_t keptCount = 0;
        BoneVertData* const oldVerts = boneData[i].boneVertData;
        const std::uint16_t oldCount = boneData[i].verts;

        for (std::uint32_t v = 0; v < oldCount; ++v) {
            if (a_vertexMap[oldVerts[v].vert] >= 0) {
                ++keptCount;
            }
        }

        if (keptCount == 0) {
            allNonEmpty = false;
        }

        BoneVertData* newVerts = new BoneVertData[keptCount];
        std::uint32_t dst = 0;
        for (std::uint32_t v = 0; v < boneData[i].verts; ++v) {
            const std::int32_t mapped = a_vertexMap[oldVerts[v].vert];
            if (mapped >= 0) {
                newVerts[dst].vert = static_cast<std::uint16_t>(mapped);
                newVerts[dst].weight = oldVerts[v].weight;
                ++dst;
            }
        }

        BoneVertData::operator delete[](oldVerts);
        boneData[i].boneVertData = newVerts;
        boneData[i].verts = static_cast<std::uint16_t>(keptCount);
    }

    return allNonEmpty;
}

// Deallocates all per-bone vertex weight arrays while retaining the bone array.
void NiSkinData::Functionf0e720()
{
    if (!boneData) {
        return;
    }

    for (std::uint32_t i = 0; i < bones; ++i) {
        BoneVertData::operator delete[](boneData[i].boneVertData);
        boneData[i].boneVertData = nullptr;
    }
}
