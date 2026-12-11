// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x158a7f0 BSLODMultiIndexTriShape::OnVisible_141330760
// Adapted bodies: none
#include "BSLODMultiIndexTriShape_158a7f0.h"

// Forward to BSGeometry::OnVisible when both LOD segments have drawable geometry.
void BSLODMultiIndexTriShape::OnVisible_141330760(NiCullingProcess& a_process, std::uint32_t a_extra)
{
    AutoMemContext context(kCullContext);

    BSFadeNode* fadeNode = shaderProperty->fadeNode;
    std::uint32_t lod1 = fadeNode->unk152 & kLodLevelMask;
    std::uint32_t lod2 = lod1 | kSingleLevelFlag;
    bool checkSecond = (fadeNode->unk153 & kLodStateMask) != kLodStateSkipSecond;

    if (HasDrawableLOD(lod1, lod2, 0, checkSecond) && HasDrawableLOD(lod1, lod2, 1, checkSecond)) {
        BSGeometry::OnVisible(a_process, a_extra);
    }
}
