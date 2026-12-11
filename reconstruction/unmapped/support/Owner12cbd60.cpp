// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x12cbd60 Owner12cbd60::DestroyRange12cbd60
// CI hash: 0x12cbd60 ?DestroyRange12cbd60@Owner12cbd60@@QEAAXPEAVElement12cbd60@@0@Z
// Adapted bodies: none.
#include "Owner12cbd60.h"

void Owner12cbd60::DestroyRange12cbd60(Element12cbd60* a_first, Element12cbd60* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject12cbd60(a_first);
    }
}
