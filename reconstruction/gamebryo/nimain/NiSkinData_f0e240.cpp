// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xf0e240 NiSkinData::~NiSkinData
// CI hash: 0xf0e240 ??1NiSkinData@@UEAA@XZ
// Adapted bodies: none
#include "NiSkinData_f0e240.h"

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
