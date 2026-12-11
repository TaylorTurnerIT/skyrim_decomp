// Source exposure: mixed (the pinned image listing and its RTTI; CrashLogger PDB names; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x75e030 PlayerCharacter::Function75e030
// Adapted bodies: none
#include "PlayerCharacter_75e030.h"

void PlayerCharacter::Function75e030()
{
    g_playerCamera31a5478->Function8f9bb0();
    g_controlMap31a5690->LoadStoredControls();
    SendHUDMessage::PopHUDMode(kText191c180);
    unk9D4 = 0xFFFFFFFF;
    Function763f20(0);
    g_inputTarget3245338->Function931430(&g_userEvents32048d0->entry78);
    g_inputTarget3245338->Function931430(&g_userEvents32048d0->entry90);
    g_inputTarget3245338->Function931430(&g_userEvents32048d0->entry250);
}
