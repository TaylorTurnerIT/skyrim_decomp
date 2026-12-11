// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xefc150 BSGeometry::LoadBinary
// Adapted bodies: none
#include <cmath>
#include "BSGeometry_efc150.h"

// Load geometry bounds (sanitizing NaNs), linked object IDs, and vertex descriptor from the stream.
void BSGeometry::LoadBinary(NiStream& a_stream)
{
    NiAVObject::LoadBinary(a_stream);
    modelBound.LoadBinaryFields(a_stream);
    if (std::isnan(modelBound.center.x) || std::isnan(modelBound.center.y) ||
        std::isnan(modelBound.center.z) || std::isnan(modelBound.radius)) {
        modelBound.ResetBound(g_zeroPoint, 0.0f);
    }
    a_stream.AddLinkID();
    a_stream.AddLinkID();
    a_stream.AddLinkID();
    {
        std::uint32_t componentSize = sizeof(vertexDesc);
        NiBinaryStream* input = a_stream.iStr;
        input->absoluteCurrentPos += input->readFn(input, &vertexDesc, sizeof(vertexDesc), &componentSize, 1);
    }
}
