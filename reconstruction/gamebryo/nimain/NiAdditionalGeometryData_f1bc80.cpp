// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1bc80 NiAdditionalGeometryData::SaveBinary
// Adapted bodies: none
#include "NiAdditionalGeometryData_f1bc80.h"

// Serialize vertex count, stream descriptors, and backing data block to the stream.
void NiAdditionalGeometryData::SaveBinary(NiStream& a_stream)
{
    NiObject::SaveBinary(a_stream);

    NiStreamSaveBinary(a_stream, &numVertices);

    std::uint32_t count = numStreams;
    NiStreamSaveBinary(a_stream, &count);

    for (std::uint32_t i = 0; i < numStreams; ++i) {
        dataStreams[i].SaveBinary(a_stream);
    }

    count = 1;
    NiStreamSaveBinary(a_stream, &count);

    bool hasBlock = (dataBlock.data != nullptr);
    NiStreamSaveBinary(a_stream, &hasBlock);

    if (hasBlock) {
        dataBlock.SaveBinary(a_stream, dataStreams, numStreams, numVertices);
    }
}
