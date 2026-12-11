// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xefa1d0 NiGeometryData::SaveBinary
// Adapted bodies: none
#include "NiGeometryData_efa1d0.h"

// Serialize geometry vertex buffers, bounds, flags, and additional geometry data link to the stream.
void NiGeometryData::SaveBinary(NiStream& a_stream)
{
    NiObject::SaveBinary(a_stream);

    std::int32_t groupID = 0;
    NiStreamSaveBinary(a_stream, groupID);
    NiStreamSaveBinary(a_stream, vertices);
    NiStreamSaveBinary(a_stream, keepFlags);
    NiStreamSaveBinary(a_stream, compressFlags);

    bool hasVertices = (vertex != nullptr);
    NiStreamSaveBinary(a_stream, hasVertices);
    if (hasVertices && unk62 != 0) {
        NiPoint3::SaveBinary(a_stream, vertex, vertices);
    }

    if (texture == nullptr) {
        dataFlags &= ~kTextureSetMask;
    }
    NiStreamSaveBinary(a_stream, dataFlags);

    std::uint32_t normalCount = vertices;
    if ((dataFlags & kNormalBinormalTangentMask) != 0) {
        normalCount *= 3;
    }

    NiStreamSaveBinary(a_stream, unk50);

    bool hasNormals = (normal != nullptr);
    NiStreamSaveBinary(a_stream, hasNormals);
    if (hasNormals && unk62 != 0) {
        NiPoint3::SaveBinary(a_stream, normal, normalCount);
    }

    bound.SaveBinary(a_stream);

    bool hasColors = (color != nullptr);
    NiStreamSaveBinary(a_stream, hasColors);
    if (hasColors && unk62 != 0) {
        SaveColors(a_stream, color, vertices);
    }

    std::uint32_t uvCount = (dataFlags & kTextureSetMask) * vertices;
    if (uvCount != 0 && texture != nullptr && unk62 != 0) {
        NiPoint2::SaveBinary(a_stream, texture, uvCount);
    }

    NiStreamSaveBinary(a_stream, static_cast<std::uint16_t>(dirtyFlags & kConsistencyMask));

    a_stream.SaveLinkID(additionalGeomData);
}
