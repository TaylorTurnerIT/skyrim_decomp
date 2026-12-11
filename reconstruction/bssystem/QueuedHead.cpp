// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: none
// 0x197ea0 QueuedHead::ctor
// CI hash: 0x197ea0 ??0QueuedHead@@QEAA@V?$BSPointerHandle@VTESObjectREFR@@@@IPEAVQueuedFile@@@Z
#include "QueuedHead.h"

QueuedHead::QueuedHead(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority, QueuedFile* a_parent) :
    QueuedFile(a_priority, a_parent),
    ref(a_ref),
    unk40(nullptr),
    unk48(nullptr)
{
}
