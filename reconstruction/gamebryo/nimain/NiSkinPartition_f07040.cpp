// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xf07040 NiSkinPartition::SaveBinary
// Adapted bodies: none
#include "NiSkinPartition_f07040.h"

// Serializes partition count, shared vertex buffer payload, and each skin partition record.
void NiSkinPartition::SaveBinary(NiStream& a_stream)
{
    NiObject::SaveBinary(a_stream);

    a_stream.oStr->WriteValue(numPartitions);
    if (partitions) {
        std::uint32_t vertexSize = static_cast<std::uint32_t>((partitions->vertexDesc << 2) & 0x3C);
        std::uint32_t vertexDataSize = vertexCount * vertexSize;
        a_stream.oStr->WriteValue(vertexDataSize);
        a_stream.oStr->WriteValue(vertexSize);
        a_stream.oStr->WriteValue(partitions->vertexDesc);

        // Acquire the shared raw buffer descriptor (which snapshots both vertex and index pointers),
        // serialize the shared vertex payload, and free the descriptor.
        TriShapeRawData* const rawData = partitions->buffData->AcquireRawData();
        a_stream.oStr->Write(rawData->rawVertexData, vertexDataSize, 1);
        delete rawData;

        for (std::uint32_t i = 0; i < numPartitions; ++i) {
            partitions[i].SaveBinary(a_stream);
        }
    }
}
