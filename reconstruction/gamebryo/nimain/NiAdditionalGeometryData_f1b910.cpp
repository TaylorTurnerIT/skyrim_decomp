// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1b910 NiAdditionalGeometryData::LoadBinary
// Adapted bodies: none
#include "NiAdditionalGeometryData_f1b910.h"

// Deserialize vertex count, stream descriptors, and backing data block from the stream.
void NiAdditionalGeometryData::LoadBinary(NiStream& a_stream)
{
    NiObject::LoadBinary(a_stream);

    NiStreamLoadBinary(a_stream, &numVertices);

    std::uint32_t streamCount;
    NiStreamLoadBinary(a_stream, &streamCount);
    numStreams = static_cast<std::uint8_t>(streamCount);

    if (numStreams != 0) {
        dataStreams = new NiAGDDataStream[numStreams];
        for (std::uint32_t i = 0; i < numStreams; ++i) {
            dataStreams[i].LoadBinary(a_stream);
        }
    }

    std::uint32_t blockCount = 0;
    NiStreamLoadBinary(a_stream, &blockCount);

    if (blockCount != 0) {
        bool hasBlock;
        NiStreamLoadBinary(a_stream, &hasBlock);
        if (hasBlock) {
            dataBlock.LoadBinary(a_stream, dataStreams, numStreams, numVertices);
        }
    }
}
