// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x1576490 BSLight::AttachCulledChildren
// Adapted bodies: none
#include "BSLight_1576490.h"

// Recursively traverse node children passing the culling test and attach their geometries.
void BSLight::AttachCulledChildren(NiAVObject* a_object, BSCullingProcess* a_culling, bool a_arg3)
{
    if (a_arg3 && !TestBit(a_object->flags, 26) && !objectNode && !TestBit(a_object->flags, 11)) {
        return;
    }
    if (!a_object) {
        return;
    }
    NiNode* node = a_object->AsNode();
    if (!node) {
        return;
    }
    if (!a_culling->TestBound(a_object->worldBound)) {
        return;
    }
    const std::uint16_t count = node->childrenSize;
    for (std::uint16_t i = 0; i < count; ++i) {
        NiAVObject* child = node->children[i];
        if (child) {
            BSGeometry* geom = child->AsGeometry();
            if (geom) {
                if (a_culling->TestBound(a_object->worldBound)) {
                    AttachGeometry(geom);
                }
            } else {
                AttachCulledChildren(child, a_culling, a_arg3);
            }
        }
    }
}
