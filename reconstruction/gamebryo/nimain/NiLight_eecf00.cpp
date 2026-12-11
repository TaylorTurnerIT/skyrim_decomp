// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xeecf00 NiLight::LoadBinary
// Adapted bodies: none
#include "NiLight_eecf00.h"

// Loads the base NiAVObject, fade scalar, and three color triplets from the stream.
void NiLight::LoadBinary(NiStream& a_stream)
{
    NiAVObject::LoadBinary(a_stream);
    a_stream.iStr->Read(&fade);
    ambient.LoadBinary(a_stream);
    diffuse.LoadBinary(a_stream);
    radius.LoadBinary(a_stream);
}
