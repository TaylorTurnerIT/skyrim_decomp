// Source exposure: mixed (the pinned image listing and its RTTI; community declarations).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x6abc00 Actor::Function6abc00
// Adapted bodies: none
#include "Actor_6abc00.h"

void Actor::Function6abc00(const std::uint32_t& a_handle)
{
    targetHandle1F0 = a_handle;
    if (targetHandle1F0 == g_nullRefHandle219e55c) {
        Function6e1bd0(0);
        Function304fd0();
    } else {
        Function6e1bd0(3);
        std::uint32_t handle = a_handle;
        Function304cf0(handle, 0);
        if (this != g_player3230778) {
            Slot70Target* target = Slot70();
            if (target) {
                target->scale78 = 1.0f;
            }
        }
    }
}
