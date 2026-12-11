// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1264f50 DestroyRange1264f50
// CI hash: 0x1264f50 ?DestroyRange1264f50@@YAXPEAVElement1264f50@@0@Z
// Adapted bodies: none.
#include "Element1264f50.h"

void DestroyRange1264f50(Element1264f50* a_first, Element1264f50* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject1264f50(a_first);
    }
}
