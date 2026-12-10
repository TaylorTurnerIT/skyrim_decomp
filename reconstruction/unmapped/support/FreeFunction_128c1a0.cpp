// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x128c1a0 Function128c1a0
// CI hash: 0x128c1a0 ?Function128c1a0@@YA_NHH@Z
// Adapted bodies: none
#include "FreeFunction_128c1a0.h"

// guess: a filter. The first value must be at least 4, and a second value of 2 always rejects.
bool Function128c1a0(std::int32_t a_unk1, std::int32_t a_unk2)
{
    if (a_unk2 == 2) {
        return false;
    }
    return a_unk1 >= 4;
}
