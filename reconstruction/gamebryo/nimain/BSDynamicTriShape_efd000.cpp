// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xefd000 BSDynamicTriShape::CreateClone
// Adapted bodies: none
#include <cstring>
#include "BSDynamicTriShape_efd000.h"

// Allocate a cloned BSDynamicTriShape, copy geometry and renderer handles, and duplicate dynamic vertex data.
NiObject* BSDynamicTriShape::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(kCloneContext);
    auto* const clone = new BSDynamicTriShape();
    BSGeometry::CopyMembers(clone, a_cloning);

    if (clone->rendererData) {
        g_renderer->DestroyDynamicTriShape(clone->rendererData);
    }
    if (rendererData) {
        g_renderer->AddRefDynamicTriShape(rendererData);
    }
    clone->rendererData = rendererData;
    clone->triangleCount = triangleCount;
    clone->vertexCount = vertexCount;

    clone->ResizeDynamicData(dataSize);
    memcpy_s(clone->dynamicData, dataSize, dynamicData, dataSize);
    return clone;
}
