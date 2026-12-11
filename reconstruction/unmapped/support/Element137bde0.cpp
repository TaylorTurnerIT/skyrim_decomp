// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x137bde0 DestroyRange137bde0
// CI hash: 0x137bde0 ?DestroyRange137bde0@@YAXPEAVElement137bde0@@0@Z
// Adapted bodies: none.
#include "Element137bde0.h"

void DestroyRange137bde0(Element137bde0* a_first, Element137bde0* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject137bde0(a_first);
    }
}
