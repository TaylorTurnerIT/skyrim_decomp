// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1285400 Owner1285400::DestroyRange1285400
// CI hash: 0x1285400 ?DestroyRange1285400@Owner1285400@@QEAAXPEAVElement1285400@@0@Z
// Adapted bodies: none.
#include "Owner1285400.h"

void Owner1285400::DestroyRange1285400(Element1285400* a_first, Element1285400* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject1285400(a_first);
    }
}
