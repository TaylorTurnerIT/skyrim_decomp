// Source exposure: mixed (community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x2e7640 TESObjectREFR::Function2e7640
// Adapted bodies: none
#include "TESObjectREFR_2e7640.h"

void TESObjectREFR::Function2e7640(NiAVObject* root, bool enable)
{
    if (root) {
        NiAVObject* bone = root->LookupBoneNodeByName(FixedStrings2e7640::Instance1544f0()->unk258, true);
        if (bone) {
            bone->SetBitZero(enable);
        }
        bone = root->LookupBoneNodeByName(FixedStrings2e7640::Instance1544f0()->unk220, true);
        if (bone) {
            bone->SetBitZero(!enable);
        }
    }
}
