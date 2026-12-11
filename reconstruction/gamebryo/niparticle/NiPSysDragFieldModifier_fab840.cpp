// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0xfab840 NiPSysDragFieldModifier::LoadBinary
// Adapted bodies: none.
#include "NiPSysDragFieldModifier_fab840.h"

// Loads the base modifier, the direction flag and the drag direction vector.
void NiPSysDragFieldModifier::LoadBinary(NiStream& a_stream)
{
    NiPSysFieldModifier::LoadBinary(a_stream);
    std::uint8_t  value;
    std::uint32_t componentSize = 1;
    a_stream.iStr->binary_read(&value, 1, &componentSize);
    useDirection = value != 0;
    LoadTriple(&directionX, a_stream);
}
