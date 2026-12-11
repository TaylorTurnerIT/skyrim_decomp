// Source exposure: mixed (community headers; CrashLogger PDB names; executable RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; TESNPC member names from community headers
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x3c6250 TESNPC::Function3c6250
// Adapted bodies: none
#include "TESNPC_3c6250.h"

CreatureSounds* TESNPC::Function3c6250()
{
    CreatureSounds* current = GetOwnCreatureSounds();
    if (!current) {
        actorBase.SetActorBaseFlag(1u << ACTOR_BASE_DATA::kFlagBit8, true, true);
        current = new CreatureSounds();
        sounds.creatureSounds = current;
    }
    return current;
}
