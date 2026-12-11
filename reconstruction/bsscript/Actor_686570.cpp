// Source exposure: mixed (the pinned image listing and its RTTI; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x686570 Actor::Function686570
// Adapted bodies: none
#include "Actor_686570.h"

void Actor::Function686570(bool a_value)
{
    if (IsDead(false)) {
        ExtraFlagged686570* record = extraList.Function17e840(kExtraType686570);
        if (!record) {
            extraList.Function171280();
            record = extraList.Function17e840(kExtraType686570);
            AddChange(0x20000);
            if (!record) {
                return;
            }
        }
        record->flag12 = a_value;
    }
}
