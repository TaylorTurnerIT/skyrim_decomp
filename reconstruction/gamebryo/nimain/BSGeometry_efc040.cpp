// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0xefc040 BSGeometry::CopyMembers
// Adapted bodies: none
#include "BSGeometry_efc040.h"

// Copy geometry members, cloned shader/alpha properties, model bound, and shared data to a clone.
void BSGeometry::CopyMembers(BSGeometry* a_dest, NiCloningProcess& a_process)
{
    BaseCopyMembers(a_dest, a_process);
    a_dest->vertexDesc = vertexDesc;
    if (shaderProperty.pointer) {
        a_dest->shaderProperty = shaderProperty.pointer->CloneMember(a_process);
    }
    if (alphaProperty.pointer) {
        a_dest->AttachProperty(alphaProperty.pointer->CloneMember(a_process));
    }
    a_dest->modelBound.AssignBound(modelBound.center, modelBound.radius);
    if (unknown140) {
        // volatile: atomic reference-count increment on shared block
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&unknown140->refCount));
        a_dest->unknown140 = unknown140;
    }
}
