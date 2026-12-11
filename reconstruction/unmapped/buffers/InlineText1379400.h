// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// InlineText1379400, Append, AppendText, a_text, a_count, heapBegin, heapEnd, heapCapacityEnd, length, inlineText, Check128bf80, a_owner, a_ok, a_message: GUESS(low)
// Adapted bodies: none.
#pragma once

#include "../wrappers/NullCheckedLogForwarders.h"
#include "CheckedCopy137a340.h"
#include "InlineTextShared.h"

// Separate function at its own address: logs a_message when a_ok is false.
void Check128bf80(void* a_owner, bool a_ok, const char* a_message);

// Text with room for 4095 characters in place; longer text moves to a heap block.
class InlineText1379400
{
public:
    static constexpr unsigned __int64 kInlineCapacity = 0xfff;

    void Append(const char* a_text, unsigned __int64 a_count);
    void AppendText(const char* a_text, unsigned __int64 a_count);

    char* heapBegin;        // 00
    char* heapEnd;          // 08
    char* heapCapacityEnd;  // 10
    unsigned __int64 length;  // 18
    char inlineText[kInlineCapacity + 1];  // 20
};
static_assert(sizeof(InlineText1379400) == 0x1020, "InlineText1379400 size");
