// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-root-includes.json
// 0xfab8e0 NiPSysDragFieldModifier::SaveBinary
// Adapted bodies: none.
#include "NiPSysDragFieldModifier_fab8e0.h"

// Saves the base modifier, the direction flag and the drag direction vector.
void NiPSysDragFieldModifier::SaveBinary(NiStream& a_stream)
{
    NiPSysFieldModifier::SaveBinary(a_stream);
    std::uint8_t  value = useDirection;
    std::uint32_t componentSize = 1;
    a_stream.oStr->binary_write(&value, 1, &componentSize);
    SaveTriple(&directionX, a_stream);
}
