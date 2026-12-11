// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf7e5d0 NiLightColorController::LoadBinary
// Adapted bodies: none
#include "NiLightColorController_f7e5d0.h"

// Loads the base controller state and the light-channel flags from the stream.
void NiLightColorController::LoadBinary(NiStream& a_stream)
{
    NiPoint3InterpController::LoadBinary(a_stream);
    a_stream.iStr->Read(&flags);
}
