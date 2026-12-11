// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xefc400 BSGeometry::SaveBinary
// Adapted bodies: none
#include "BSGeometry_efc400.h"

// Serialize geometry bounds, linked properties/skin, and vertex descriptor to the stream.
void BSGeometry::SaveBinary(NiStream& a_stream)
{
    NiAVObject::SaveBinary(a_stream);
    modelBound.SaveBinary(a_stream);
    a_stream.SaveLinkID(skinInstance);
    a_stream.SaveLinkID(shaderProperty);
    a_stream.SaveLinkID(alphaProperty);
    std::uint32_t componentSize = sizeof(vertexDesc);
    NiBinaryStream* output = a_stream.oStr;
    output->absoluteCurrentPos += output->writeFn(output, &vertexDesc, sizeof(vertexDesc), &componentSize, 1);
}
