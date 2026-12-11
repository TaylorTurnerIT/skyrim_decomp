// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1442b90 Owner1442b90::DestroyRange1442b90
// CI hash: 0x1442b90 ?DestroyRange1442b90@Owner1442b90@@QEAAXPEAVElement1442b90@@0@Z
// Adapted bodies: none.
#include "Owner1442b90.h"

void Owner1442b90::DestroyRange1442b90(Element1442b90* a_first, Element1442b90* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject1442b90(a_first);
    }
}
