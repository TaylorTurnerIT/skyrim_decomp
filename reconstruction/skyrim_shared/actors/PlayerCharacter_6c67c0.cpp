// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x6c67c0 PlayerCharacter::Function6c67c0
// Adapted bodies: none known. The origin check reports TestBit as similar to momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (CC0-1.0); those files were not opened while drafting; nothing was adapted from them.
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_004e0000_o2.cpp:49422 (TestBit resembles it; found by the author's similarity scan after drafting; the body was not opened while drafting; nothing was adapted from it; CC0-1.0)
#include "PlayerCharacter_6c67c0.h"

void PlayerCharacter::Function6c67c0(void* a_source, float a_before, float a_change)
{
    UpdateCachedValueData();
    if (!TestBit(g_settingsHolder3223e18->flags340, 1)) {
        UpdateMovementSpeed();
    }
    if (this == g_actor31df300 && !(a_change >= 0.0f)) {
        const float weight = g_player3230778->actorValueOwner.GetActorValue(kInventoryWeight6c67c0);
        if (!(weight > a_before) && weight > a_before + a_change) {
            g_player3230778->Function74ce20(true);
        }
    }
}
