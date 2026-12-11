// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xeeb980 NiObjectNET::MoveExtraDataFrom
// Adapted bodies: none
#include "NiObjectNET_eeb980.h"

// Transfer all extra-data entries from a_other onto this object under the global write lock.
void NiObjectNET::MoveExtraDataFrom(NiObjectNET* a_other)
{
    BSWriteLockGuard locker(g_extraDataLock);
    SetExtraDataSize(static_cast<std::uint16_t>(static_cast<std::uint32_t>(a_other->GetExtraDataSize()) + GetExtraDataSize()));
    while (a_other->GetExtraDataSize() != 0) {
        NiExtraData* const entry = a_other->extra[0];
        AddExtraData(entry);
        a_other->RemoveExtraDataAt(0);
    }
}
