// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x128c360 Function128c360
// CI hash: 0x128c360 ?Function128c360@@YA_NHH@Z
// Adapted bodies: none
#include "FreeFunction_128c360.h"

// guess: a filter. A first value of 9, or a second value of at least 3, defers to the global switch.
bool Function128c360(std::int32_t a_unk1, std::int32_t a_unk2)
{
    if (a_unk1 != 9 && a_unk2 < 3) {
        return false;
    }
    return gUnk3351351;
}
