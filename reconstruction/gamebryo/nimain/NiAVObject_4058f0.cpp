// Source exposure: mixed (community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x4058f0 NiAVObject::GetTotalMass4058f0
// Adapted bodies: none
#include "NiAVObject_4058f0.h"

float NiAVObject::GetTotalMass4058f0(NiAVObject* object)
{
    float total = 0.0f;
    if (object) {
        bhkCollisionObject* collision = object->GetCollisionObject();
        if (collision) {
            bhkRigidBody* rigidBody = collision->GetRigidBody();
            hkpRigidBody* body = rigidBody ? rigidBody->referencedObject : nullptr;
            if (body) {
                hkpMotion& bodyMotion = body->motion;
                total = bodyMotion.GetMass();
            }
        }
        NiNode* node = object->AsNode();
        // Only nodes that have children are visited.
        if (node && node->children._freeIdx != 0) {
            for (std::uint32_t i = 0; i < node->children._freeIdx; ++i) {
                total += GetTotalMass4058f0(node->children._data[i].get());
            }
        }
    }
    return total;
}
