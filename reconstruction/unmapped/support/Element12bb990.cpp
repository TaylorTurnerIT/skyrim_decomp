// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x12bb990 DestroyRange12bb990
// CI hash: 0x12bb990 ?DestroyRange12bb990@@YAXPEAVElement12bb990@@0@Z
// Adapted bodies: none.
#include "Element12bb990.h"

void DestroyRange12bb990(Element12bb990* a_first, Element12bb990* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject12bb990(a_first);
    }
}
