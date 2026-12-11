// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1450310 DestroyRange1450310
// CI hash: 0x1450310 ?DestroyRange1450310@@YAXPEAVElement1450310@@0@Z
// Adapted bodies: none.
#include "Element1450310.h"

void DestroyRange1450310(Element1450310* a_first, Element1450310* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject1450310(a_first);
    }
}
