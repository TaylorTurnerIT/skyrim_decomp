// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x140f520 DestroyRange140f520
// CI hash: 0x140f520 ?DestroyRange140f520@@YAXPEAVElement140f520@@0@Z
// Adapted bodies: none.
#include "Element140f520.h"

void DestroyRange140f520(Element140f520* a_first, Element140f520* a_last)
{
    for (; a_first != a_last; ++a_first) {
        DestroyObject140f520(a_first);
    }
}
