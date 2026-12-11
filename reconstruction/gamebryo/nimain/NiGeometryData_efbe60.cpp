// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-root-includes.json
// 0xefbe60 NiGeometryData::dtor_deleting
// CI hash: 0xefbe60 ??_GNiGeometryData@@UEAAPEAXI@Z
// Adapted bodies: none
#include "NiGeometryData_efbe60.h"

// Release additional geometry data and free the vertex, normal, color, and texture buffers.
NiGeometryData::~NiGeometryData()
{
    additionalGeomData = nullptr;
    DeallocateBuffer(vertex);
    DeallocateBuffer(normal);
    DeallocateBuffer(color);
    DeallocateBuffer(texture);
}
