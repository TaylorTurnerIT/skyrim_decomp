// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x158a470 BSLODMultiIndexTriShape::CreateClone
// Adapted bodies: none
#include "BSLODMultiIndexTriShape_158a470.h"

// Clone this LOD multi-index tri-shape and copy its per-LOD primitive counts.
NiObject* BSLODMultiIndexTriShape::CreateClone(NiCloningProcess& a_cloning)
{
    AutoMemContext context(kCloneContext);
    BSLODMultiIndexTriShape* clone = new BSLODMultiIndexTriShape();
    BSMultiIndexTriShape::CopyMembers(clone, a_cloning);
    for (std::size_t seg = 0; seg < 2; ++seg) {
        for (std::size_t lod = 0; lod < 3; ++lod) {
            clone->uiNumPrimitivesA[lod][seg] = uiNumPrimitivesA[lod][seg];
        }
    }
    clone->lodMode = lodMode;
    return reinterpret_cast<NiObject*>(clone);
}
