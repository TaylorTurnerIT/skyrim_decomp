// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters1.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// FixedText12fb270, Append, AppendText, a_text, a_count, unk00, length, text, kCapacity: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "../wrappers/GuardedLogEmitters1.h"
#include "CheckedCopy12ffbe0.h"
#include "InlineTextShared.h"

// Text with room for 127 characters; appending more keeps only what fits.
class FixedText12fb270
{
public:
    static constexpr unsigned __int64 kCapacity = 0x7f;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    unsigned __int64 unk00;   // 00
    unsigned __int64 length;  // 08
    char text[kCapacity + 1];  // 10
};
static_assert(sizeof(FixedText12fb270) == 0x90, "FixedText12fb270 size");
