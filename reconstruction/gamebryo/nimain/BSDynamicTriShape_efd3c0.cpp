// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xefd3c0 BSDynamicTriShape::SaveBinary
// Adapted bodies: none
#include "BSDynamicTriShape_efd3c0.h"

// Save the base tri-shape followed by the dynamic buffer size and bytes.
void BSDynamicTriShape::SaveBinary(NiStream& a_stream)
{
    BSTriShape::SaveBinary(a_stream);
    NiStreamSaveBinary(a_stream, &dataSize);
    NiStreamSaveBinary(a_stream, static_cast<const std::uint8_t*>(dynamicData), dataSize);
}
