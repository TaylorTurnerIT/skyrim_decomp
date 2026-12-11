// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters3.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// InlineText13e00b0, Append, AppendText, a_text, a_count, heapBegin, heapEnd, heapCapacityEnd, length, inlineText: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "../wrappers/GuardedLogEmitters3.h"
#include "CheckedCopy13e2a80.h"
#include "InlineTextShared.h"

// Text with room for 2095 characters in place; longer text moves to a heap block.
class InlineText13e00b0
{
public:
    static constexpr unsigned __int64 kInlineCapacity = 0x82f;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    char* heapBegin;        // 00
    char* heapEnd;          // 08
    char* heapCapacityEnd;  // 10
    unsigned __int64 length;  // 18
    char inlineText[kInlineCapacity + 1];  // 20
};
static_assert(sizeof(InlineText13e00b0) == 0x850, "InlineText13e00b0 size");
