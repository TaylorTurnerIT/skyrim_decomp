// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x12a3210 Owner12a3210::DestroyRange12a3210
// CI hash: 0x12a3210 ?DestroyRange12a3210@Owner12a3210@@QEAAXPEAVElement12a3210@@0@Z
// Adapted bodies: none.
#include "Owner12a3210.h"

void Owner12a3210::DestroyRange12a3210(Element12a3210* a_first, Element12a3210* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject12a3210(a_first);
    }
}
