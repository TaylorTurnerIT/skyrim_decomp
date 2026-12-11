// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters2.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// InlineText13a91c0, Append, AppendText, a_text, a_count, heapBegin, heapEnd, heapCapacityEnd, length, inlineText: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "../wrappers/GuardedLogEmitters2.h"
#include "CheckedCopy13ac3c0.h"
#include "InlineTextShared.h"

// Text with room for 1999 characters in place; longer text moves to a heap block.
class InlineText13a91c0
{
public:
    static constexpr unsigned __int64 kInlineCapacity = 0x7cf;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    char* heapBegin;        // 00
    char* heapEnd;          // 08
    char* heapCapacityEnd;  // 10
    unsigned __int64 length;  // 18
    char inlineText[kInlineCapacity + 1];  // 20
};
static_assert(sizeof(InlineText13a91c0) == 0x7f0, "InlineText13a91c0 size");
