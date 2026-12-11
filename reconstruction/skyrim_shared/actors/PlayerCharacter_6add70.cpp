// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x6add70 Character::GetPitch
// Adapted bodies: none
#include "PlayerCharacter_6add70.h"

float Character::GetPitch()
{
    bool flag = false;
    float pitch = 0.0f;
    AnimationVariableNames1544f0* names = Function1544f0();
    GetGraphVariableImpl3(names->flagName5B0, flag);
    if (flag) {
        names = Function1544f0();
        GetGraphVariableImpl1(names->pitchName550, pitch);
        return -pitch;
    }
    return angleX;
}
