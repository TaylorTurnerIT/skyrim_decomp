// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xa004e0 Actor::Functiona004e0
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); those files were not opened while drafting; nothing was adapted from them.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (TestBit resembles it; found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
#include "Actor_a004e0.h"

float Actor::Functiona004e0(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackId, Actor* a_self, const BSFixedString& a_name)
{
    const std::int32_t value = Function443320(a_name.data);
    if (value == kActorValueNotFound) {
        Functiona0e650(a_name.data, kText19952c0, a_vm, a_stackId);
        return 0.0f;
    }
    ActorValueOwner* owner = !a_self->IsDisabled() ? &a_self->actorValueOwner : &a_self->data.objectReference->actorValueOwner;
    return owner->GetActorValue(value);
}
