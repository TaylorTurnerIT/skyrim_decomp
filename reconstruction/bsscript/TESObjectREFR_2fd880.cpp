// Source exposure: mixed (community headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x2fd880 TESObjectREFR::Function2fd880
// Adapted bodies: none
#include "TESObjectREFR_2fd880.h"

bool TESObjectREFR::Function2fd880(NiAVObject2fd880* root, NameTarget2fd880* sink)
{
    const bool searchable = HasSearchableBase();
    SearchResult2fd880* start = nullptr;
    BSFixedString name;
    bool result = false;
    if (searchable) {
        start = Function2eeb70();
    }
    if (root->Function549600(start, &name)) {
        result = true;
        sink->Function19ebc0(name.data, false);
    }
    return result;
}
