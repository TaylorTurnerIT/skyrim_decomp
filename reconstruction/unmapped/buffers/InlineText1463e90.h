// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters4.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// InlineText1463e90, Append, AppendText, a_text, a_count, heapBegin, heapEnd, heapCapacityEnd, length, inlineText: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "../wrappers/GuardedLogEmitters4.h"
#include "CheckedCopy146e6c0.h"
#include "InlineTextShared.h"

// Text with room for 1499 characters in place; longer text moves to a heap block.
class InlineText1463e90
{
public:
    static constexpr unsigned __int64 kInlineCapacity = 0x5db;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    char* heapBegin;        // 00
    char* heapEnd;          // 08
    char* heapCapacityEnd;  // 10
    unsigned __int64 length;  // 18
    char inlineText[kInlineCapacity + 1];  // 20
};
static_assert(sizeof(InlineText1463e90) == 0x600, "InlineText1463e90 size");
