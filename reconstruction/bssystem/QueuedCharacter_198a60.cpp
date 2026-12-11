// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: none
// 0x198a60 QueuedCharacter::ctor
// CI hash: 0x198a60 ??0QueuedCharacter@@QEAA@V?$BSPointerHandle@VTESObjectREFR@@@@I@Z
#include "QueuedCharacter_198a60.h"

QueuedCharacter::QueuedCharacter(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority) :
    QueuedActor(a_ref, a_priority),
    unk2E0(nullptr),
    unk2E8(nullptr)
{
}
