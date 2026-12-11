// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: none
// 0x198280 QueuedTree::ctor
// CI hash: 0x198280 ??0QueuedTree@@QEAA@V?$BSPointerHandle@VTESObjectREFR@@@@I@Z
// 0x1985c0 QueuedTree::AddTreeToManager
// CI hash: 0x1985c0 ?AddTreeToManager@QueuedTree@@QEAAXPEAVNiAVObject@@@Z
#include "QueuedTree_198280.h"

QueuedTree::QueuedTree(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority) :
    QueuedReference(a_ref, a_priority)
{
}

// Hands a loaded tree node to the tree manager.
void QueuedTree::AddTreeToManager(NiAVObject* a_3d)
{
    if (!a_3d) {
        return;
    }
    if (a_3d->GetRTTI() == &g_bsTreeNodeRTTI) {
        BSTreeManager::QInstance()->AddTreeNode(a_3d);
        return;
    }
    if (a_3d->GetRTTI() == &g_niNodeRTTI) {
        BSTreeManager::QInstance()->AddNode(a_3d);
    }
}
