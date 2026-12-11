// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters3.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// FixedText13d4ab0, Append, AppendText, a_text, a_count, unk00, length, text, kCapacity: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "../wrappers/GuardedLogEmitters3.h"
#include "CheckedCopy13d7490.h"
#include "InlineTextShared.h"

// Text with room for 4095 characters; appending more keeps only what fits.
class FixedText13d4ab0
{
public:
    static constexpr unsigned __int64 kCapacity = 0xfff;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    unsigned __int64 unk00;   // 00
    unsigned __int64 length;  // 08
    char text[kCapacity + 1];  // 10
};
static_assert(sizeof(FixedText13d4ab0) == 0x1010, "FixedText13d4ab0 size");
