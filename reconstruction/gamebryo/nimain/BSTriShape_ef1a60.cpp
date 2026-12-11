// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xef1a60 BSTriShape::CreateClone
// Adapted bodies: none
#include "BSTriShape_ef1a60.h"

NiObject* BSTriShape::CreateClone(NiCloningProcess& a_cloning)
{
    ScopedMemContext context(kCloneContext);
    BSTriShape* clone = new BSTriShape();
    BSGeometry::CopyMembers(clone, a_cloning);
    if (clone->rendererData) {
        g_renderer->DestroyTriShape(clone->rendererData);
    }
    if (rendererData) {
        g_renderer->AddRefTriShape(rendererData);
    }
    clone->rendererData = rendererData;
    clone->triangleCount = triangleCount;
    clone->vertexCount = vertexCount;
    return reinterpret_cast<NiObject*>(clone);
}
