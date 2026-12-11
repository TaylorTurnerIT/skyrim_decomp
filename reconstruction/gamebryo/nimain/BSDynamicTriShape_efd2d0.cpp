// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xefd2d0 BSDynamicTriShape::LoadBinary
// Adapted bodies: none
#include "BSDynamicTriShape_efd2d0.h"

// Load the base tri-shape, resize the dynamic buffer if needed, and read its bytes.
void BSDynamicTriShape::LoadBinary(NiStream& a_stream)
{
    BSTriShape::LoadBinary(a_stream);

    std::uint32_t newSize = 0;
    NiStreamLoadBinary(a_stream, &newSize);
    ResizeDynamicData(newSize);
    NiStreamLoadBinary(a_stream, static_cast<std::uint8_t*>(dynamicData), dataSize);
}
