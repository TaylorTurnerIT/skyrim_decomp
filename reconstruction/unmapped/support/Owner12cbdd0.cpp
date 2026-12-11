// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x12cbdd0 Owner12cbdd0::DestroyRange12cbdd0
// CI hash: 0x12cbdd0 ?DestroyRange12cbdd0@Owner12cbdd0@@QEAAXPEAVElement12cbdd0@@0@Z
// Adapted bodies: none.
#include "Owner12cbdd0.h"

void Owner12cbdd0::DestroyRange12cbdd0(Element12cbdd0* a_first, Element12cbdd0* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject12cbdd0(a_first);
    }
}
