// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x6cc3d0 Actor::HandleHealthDamage
// Adapted bodies: none
#include "Actor_6cc3d0.h"

void Actor::HandleHealthDamage(Actor* a_attacker, float a_damage)
{
    if (!IsDead(false)) {
        const float health = actorValueOwner.GetActorValue(kHealth6cc3d0);
        if (!Function6cef50(a_attacker, health) && !(health > 0.0f)) {
            Kill_impl2(a_attacker, a_damage, true, false);
        }
    }
}
