// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// InlineText12f5ae0, Append, AppendText, a_text, a_count, heapBegin, heapEnd, heapCapacityEnd, length, inlineText, Check128c000, a_owner, a_ok, a_message: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "CheckedCopy12f7890.h"
#include "InlineTextShared.h"

// Separate function at its own address: logs a_message when a_ok is false.
void Check128c000(void* a_owner, bool a_ok, const char* a_message);

// Text with room for 499 characters in place; longer text moves to a heap block.
class InlineText12f5ae0
{
public:
    static constexpr unsigned __int64 kInlineCapacity = 0x1f3;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    char* heapBegin;        // 00
    char* heapEnd;          // 08
    char* heapCapacityEnd;  // 10
    unsigned __int64 length;  // 18
    char inlineText[kInlineCapacity + 1];  // 20
};
static_assert(sizeof(InlineText12f5ae0) == 0x218, "InlineText12f5ae0 size");
