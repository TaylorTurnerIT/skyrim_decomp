// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf1d5e0 NiAdditionalGeometryData::dtor_deleting
// CI hash: 0xf1d5e0 ??_GNiAdditionalGeometryData@@UEAAPEAXI@Z
// Adapted bodies: none
#include "NiAdditionalGeometryData_f1d5e0.h"

// Release the owned data block, clear stream descriptors, and free the stream array.
NiAdditionalGeometryData::~NiAdditionalGeometryData()
{
    if (dataBlock && ownsData) {
        NiFree(dataBlock);
    }
    dataBlock = nullptr;
    dataBlockSize = 0;
    unknown31 = false;
    unknown32 = false;
    ownsData = false;

    for (std::uint32_t i = 0; i < numStreams; ++i) {
        ClearDataStream(i);
    }

    delete[] dataStreams;
}
