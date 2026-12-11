// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf7e660 NiLightColorController::SaveBinary
// Adapted bodies: none
#include "NiLightColorController_f7e660.h"

// Saves the base controller state and the light-channel flags to the stream.
void NiLightColorController::SaveBinary(NiStream& a_stream)
{
    NiPoint3InterpController::SaveBinary(a_stream);
    a_stream.oStr->Write(&flags);
}
