// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xeecfb0 NiLight::SaveBinary
// Adapted bodies: none
#include "NiLight_eecfb0.h"

// Saves the base NiAVObject, fade scalar, and three color triplets to the stream.
void NiLight::SaveBinary(NiStream& a_stream)
{
    NiAVObject::SaveBinary(a_stream);
    a_stream.oStr->Write(&fade);
    ambient.SaveBinary(a_stream);
    diffuse.SaveBinary(a_stream);
    radius.SaveBinary(a_stream);
}
