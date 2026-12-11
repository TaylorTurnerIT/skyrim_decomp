// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf0ebc0 NiSkinData::dtor_deleting
// CI hash: 0xf0ebc0 ??_GNiSkinData@@UEAAPEAXI@Z
// Adapted bodies: none
#include "NiSkinData_f0ebc0.h"

// Release each bone's vertex weight array, free the bone array, and release the skin partition.
NiSkinData::~NiSkinData()
{
    if (boneData) {
        for (std::uint32_t i = 0; i < bones; ++i) {
            delete[] boneData[i].boneVertData;
            boneData[i].boneVertData = nullptr;
        }
    }
    delete[] boneData;
}
