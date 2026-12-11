// Source exposure: mixed (community headers; CrashLogger PDB names; executable RTTI; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; TESNPC member names from community headers
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x3bf6d0 TESNPC::SetHairColor
// Adapted bodies: none
#include "TESNPC_3bf6d0.h"

void TESNPC::SetHairColor(BGSColorForm* hairColor)
{
    HeadRelatedData* data = headRelatedData;
    if (!data) {
        if (!hairColor) {
            return;
        }
        data = new HeadRelatedData();
        headRelatedData = data;
        if (!data) {
            return;
        }
    }
    data->hairColor = hairColor;
}
