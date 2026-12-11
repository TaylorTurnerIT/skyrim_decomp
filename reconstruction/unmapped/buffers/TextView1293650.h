// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// TextView1293650, a_data, a_size, data, size: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "TextViewShared.h"

// A pointer and a character count; a non-null pointer must come with a non-zero count.
class TextView1293650
{
public:
    TextView1293650(const char* a_data, unsigned __int64 a_size);

    const char* data;       // 00
    unsigned __int64 size;  // 08
};
static_assert(sizeof(TextView1293650) == 0x10, "TextView1293650 size");
