// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xff60a0 BSSubIndexTriShape::LoadBinary
// Adapted bodies: none
#include "BSSubIndexTriShape_ff60a0.h"

// Load the base tri-shape followed by segment records and initialize segment visibility/count state.
void BSSubIndexTriShape::LoadBinary(NiStream& a_stream)
{
    BSTriShape::LoadBinary(a_stream);

    delete[] segmentData;

    NiStreamLoadBinary(a_stream, &numSegments);
    segmentData = new SegmentEntry[numSegments];

    for (std::uint32_t i = 0; i < numSegments; ++i) {
        std::uint8_t flags;
        NiStreamLoadBinary(a_stream, &flags);
        NiStreamLoadBinary(a_stream, &segmentData[i].startIndex);
        NiStreamLoadBinary(a_stream, &segmentData[i].numPrimitives);
        segmentData[i].unknown08 = 0;
        if (segmentData[i].numPrimitives == 0) {
            segmentData[i].unknown0C = 0;
            segmentData[i].startIndex = 0;
        } else {
            segmentData[i].unknown0C = segmentData[i].numPrimitives;
        }
    }

    segmentData[0].unknown10 = 1;
    segmentData[0].unknown0C = triangleCount;

    for (std::uint32_t i = 1; i < numSegments; ++i) {
        segmentData[i].unknown10 = 0;
        if (segmentData[i].numPrimitives != 0) {
            segmentData[i].unknown08 = 1;
        }
    }

    unknown170 = false;
    unkSegCount = numSegments;
}
