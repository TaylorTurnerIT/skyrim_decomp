// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xa00940 Actor::Functiona00940
// Adapted bodies: none
#include "Actor_a00940.h"

std::int32_t Actor::Functiona00940(BSScript::IVirtualMachine* a_vm, std::uint32_t a_stackId, Actor* a_self, std::int32_t a_hand)
{
    AIProcess* process = a_self->currentProcess;
    if (process) {
        TESForm* held;
        if (a_hand == 0) {
            held = process->GetEquippedLeftHand();
        } else if (a_hand == 1) {
            held = process->GetEquippedRightHand();
        } else {
            a_vm->TraceStack(kText19953d8, a_stackId, 2);
            return 0;
        }
        if (held) {
            return held->GetEquippedItemTypeId();
        }
    } else {
        WritePapyrusLog(a_self, kText1995420, a_vm, a_stackId, 2);
    }
    return 0;
}
