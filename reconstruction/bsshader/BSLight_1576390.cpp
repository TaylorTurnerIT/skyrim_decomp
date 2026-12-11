// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0x1576390 BSLight::AttachObject
// Adapted bodies: none
#include "BSLight_1576390.h"

// Attach a scene node or geometry object to this light when eligibility checks pass.
void BSLight::AttachObject(NiAVObject* a_object, BSCullingProcess* a_culling, bool a_arg3)
{
    if (Unk_03()) {
        return;
    }
    NiNode* node = a_object ? a_object->AsNode() : nullptr;
    if (a_arg3 && !TestBit(a_object->flags, 26) && !objectNode && !TestBit(a_object->flags, 11)) {
        return;
    }
    if (node && !(a_object->flags & 1) && node->worldBoundRadiusBits != 0) {
        AttachNodeChildren(node, a_culling, a_arg3);
        return;
    }
    if (a_object && a_object->AsGeometry()) {
        if (!a_arg3 || TestBit(a_object->flags, 26) || objectNode || TestBit(a_object->flags, 11)) {
            AttachGeometry(static_cast<BSGeometry*>(a_object));
        }
    }
}
