// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xefc9f0 BSGeometry::ProcessClone
// Adapted bodies: none
#include "BSGeometry_efc9f0.h"

// Resolve cloned skin instance ownership and re-run shader geometry setup during cloning.
void BSGeometry::ProcessClone(NiCloningProcess& a_cloning)
{
    NiAVObject::ProcessClone(a_cloning);

    NiObject* cloneObj = nullptr;
    a_cloning.GetClone(this, cloneObj);
    auto* const clone = static_cast<BSGeometry*>(cloneObj);

    if (skinInstance) {
        NiObject* skinClone = nullptr;
        if (a_cloning.GetClone(skinInstance, skinClone)) {
            clone->skinInstance = static_cast<NiSkinInstance*>(skinClone);
        } else {
            clone->skinInstance = static_cast<NiSkinInstance*>(skinInstance->CreateClone(a_cloning));
            skinInstance->ProcessClone(a_cloning);
        }
    }

    if (clone->shaderProperty) {
        clone->shaderProperty->SetupGeometry(this);
    }
}
