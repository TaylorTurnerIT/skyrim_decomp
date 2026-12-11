// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters1.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// FixedText1259dd0, Append, AppendText, a_text, a_count, unk00, length, text, kCapacity: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "../wrappers/GuardedLogEmitters1.h"
#include "CheckedCopy125ab80.h"
#include "InlineTextShared.h"

// Text with room for 255 characters; appending more keeps only what fits.
class FixedText1259dd0
{
public:
    static constexpr unsigned __int64 kCapacity = 0xff;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    unsigned __int64 unk00;   // 00
    unsigned __int64 length;  // 08
    char text[kCapacity + 1];  // 10
};
static_assert(sizeof(FixedText1259dd0) == 0x110, "FixedText1259dd0 size");
