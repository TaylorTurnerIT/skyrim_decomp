// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0xeeb080 NiObjectNET::RemoveExtraDataAt
// Adapted bodies: none known. The origin check reports NiObjectNET::RemoveExtraDataAt as similar to CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiObjectNET.cpp:253 (MIT); that file was not opened while drafting and nothing was adapted from it.
#include "NiObjectNET_eeb080.h"

// Remove the extra-data entry at a_extraDataIndex under the global write lock.
bool NiObjectNET::RemoveExtraDataAt(std::uint16_t a_extraDataIndex)
{
    BSWriteLockGuard locker(g_extraDataLock);
    if (a_extraDataIndex < extraDataSize) {
        DeleteExtraData(a_extraDataIndex);
        return true;
    }
    return false;
}
