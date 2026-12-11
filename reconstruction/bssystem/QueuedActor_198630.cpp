// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: none
// 0x198630 QueuedActor::ctor
// CI hash: 0x198630 ??0QueuedActor@@QEAA@V?$BSPointerHandle@VTESObjectREFR@@@@I@Z
#include "QueuedActor_198630.h"

QueuedActor::QueuedActor(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority) :
    QueuedReference(a_ref, a_priority)
{
}
