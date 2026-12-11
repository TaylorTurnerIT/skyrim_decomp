// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1264ee0 DestroyRange1264ee0
// CI hash: 0x1264ee0 ?DestroyRange1264ee0@@YAXPEAVElement1264ee0@@0@Z
// Adapted bodies: none.
#include "Element1264ee0.h"

void DestroyRange1264ee0(Element1264ee0* a_first, Element1264ee0* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject1264ee0(a_first);
    }
}
