// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Function101e2d0, CounterHolder, unknown00, unknown128: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

struct CounterHolder
{
    std::uint8_t  unknown00[0x128];  // 000
    std::uint32_t unknown128;        // 128
};
static_assert(offsetof(CounterHolder, unknown128) == 0x128, "unknown128 offset");

void Function101e2d0(CounterHolder* a_object, bool a_decrement);
