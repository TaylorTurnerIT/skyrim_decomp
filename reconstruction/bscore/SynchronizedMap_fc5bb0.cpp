// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0xfc5bb0 SynchronizedMap_fc5bb0::Functionfc5bb0
// CI hash: 0xfc5bb0 ?Functionfc5bb0@SynchronizedMap_fc5bb0@@QEAA_NPEBX@Z
// Adapted bodies: none
#include "SynchronizedMap_fc5bb0.h"

bool SynchronizedMap_fc5bb0::Functionfc5bb0(const void* a_key)
{
    AutoLockfc5bb0 guard(spinLock);
    Cursorfc5bb0* cursor = GetThreadCursorfc4fb0();
    return cursor->Erasefc5c60(cursor->table->HashKey(a_key), a_key);
}
