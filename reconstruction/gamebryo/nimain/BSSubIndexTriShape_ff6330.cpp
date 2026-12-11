// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xff6330 BSSubIndexTriShape::SaveBinary
// Adapted bodies: none
#include "BSSubIndexTriShape_ff6330.h"

// Save the base tri-shape followed by the segment count and per-segment index spans.
void BSSubIndexTriShape::SaveBinary(NiStream& a_stream)
{
    BSTriShape::SaveBinary(a_stream);
    NiStreamSaveBinary(a_stream, &numSegments);
    for (std::uint32_t i = 0; i < numSegments; ++i) {
        {
            std::uint8_t flag = 0;
            NiStreamSaveBinary(a_stream, &flag);
        }
        NiStreamSaveBinary(a_stream, &segmentData[i].startIndex);
        NiStreamSaveBinary(a_stream, &segmentData[i].numPrimitives);
    }
}
