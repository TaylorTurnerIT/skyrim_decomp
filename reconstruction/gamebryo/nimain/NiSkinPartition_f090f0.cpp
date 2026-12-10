// Source exposure: mixed (community headers, symbol tables, and pinned-image analysis).
// Code origin: original reconstruction from pinned-image analysis; the header it includes carries one adapted body.
// Adapted bodies: none in this file; the NiRefObject destructor defined in NiSkinPartition_f090f0.h is adapted from CommonLibSSE-NG (stated there).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-reconstruction.json
// 0xf090f0 NiSkinPartition::~NiSkinPartition

#include "NiSkinPartition_f090f0.h"

// Releases the partition array; the NiObject and NiRefObject base destructors run after this body.
NiSkinPartition::~NiSkinPartition()
{
    delete[] partitions;
}
