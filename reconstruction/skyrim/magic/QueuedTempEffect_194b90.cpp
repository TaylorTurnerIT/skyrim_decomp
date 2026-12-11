// Source exposure: mixed (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Adapted bodies: none
// 0x194b90 QueuedTempEffect::ctor
// CI hash: 0x194b90 ??0QueuedTempEffect@@QEAA@PEAVBSTempEffect@@E@Z
#include "QueuedTempEffect_194b90.h"

QueuedTempEffect::QueuedTempEffect(BSTempEffect* a_effect, std::uint8_t a_priority) :
    IOTask(a_priority),
    target(a_effect)
{
}
