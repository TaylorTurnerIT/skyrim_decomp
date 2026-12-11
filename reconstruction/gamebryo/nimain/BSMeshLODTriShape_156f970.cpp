// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x156f970 BSMeshLODTriShape::CreateClone
// Adapted bodies: none
#include "BSMeshLODTriShape_156f970.h"

// Clone this mesh LOD tri-shape and copy its per-LOD triangle counts.
NiObject* BSMeshLODTriShape::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(kCloneContext);
    BSMeshLODTriShape* clone = new BSMeshLODTriShape();
    BSTriShape::CopyMembers(clone, a_cloning);
    for (std::size_t lod = 0; lod < 3; ++lod) {
        clone->lodTriangleCounts[lod] = lodTriangleCounts[lod];
    }
    clone->lodMode = lodMode;
    return reinterpret_cast<NiObject*>(clone);
}
