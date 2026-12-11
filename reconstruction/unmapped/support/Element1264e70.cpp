// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1264e70 DestroyRange1264e70
// CI hash: 0x1264e70 ?DestroyRange1264e70@@YAXPEAVElement1264e70@@0@Z
// Adapted bodies: none.
#include "Element1264e70.h"

void DestroyRange1264e70(Element1264e70* a_first, Element1264e70* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject1264e70(a_first);
    }
}
