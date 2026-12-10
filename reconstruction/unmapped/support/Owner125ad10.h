// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Owner125ad10, unk00, unk08, unk10, unk18: GUESS(low) STANDIN; the original owner is unknown
#pragma once

#include <cstddef>
#include <cstdint>

#include "Function_10d6a0.h"

class Owner125ad10
{
public:
    ~Owner125ad10();

    std::uint64_t   unk00;  // 00
    Function_10d6a0 unk08;  // 08
    std::uint64_t   unk10;  // 10
    Function_10d6a0 unk18;  // 18
};
static_assert(offsetof(Owner125ad10, unk08) == 0x08, "unk08 offset");
static_assert(offsetof(Owner125ad10, unk18) == 0x18, "unk18 offset");
