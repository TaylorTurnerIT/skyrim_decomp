// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters1.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1270a00 InlineText1270a00::Append
// CI hash: 0x1270a00 ?Append@InlineText1270a00@@QEAAXPEBD_K@Z
// Adapted bodies: none.
#include "InlineText1270a00.h"

// guess: a logging macro; the target repeats this sequence at each use instead of calling a function.
// Logs one warning line through the console and the log sink, unless the channel filters it out.
#define INLINETEXT_WARN(a_message)                                                          \
    do {                                                                                    \
        if (!LogFilter_128c360(gLogChannel_20d5024, 3)) {                                   \
            if (LogConsoleEn_128c380() && LogVerbosity_128c340(gLogChannel_20d5024) <= 3) { \
                LogConsole_12586a0(3, Text_1acd380, a_message);                             \
            }                                                                               \
            if (LogSinkEn_128c1a0(3, gLogChannel_20d5024)) {                                \
                LogSink_12586e0(3, Text_1acd380, a_message);                                \
            }                                                                               \
        }                                                                                   \
    } while (0)

// Appends a_count characters of a_text, moving the text to the heap once it no longer fits in place.
void InlineText1270a00::Append(const char* a_text, unsigned __int64 a_count)
{
    if (a_text) {
        AppendText(a_text, a_count);
        return;
    }
    if (a_count) {
        INLINETEXT_WARN(Text_1acd328);
    }
}

// Appends a_count characters of a_text; an empty run changes nothing.
// inline: the pinned image has no separate copy of this body; Append at 0x1270a00 contains it.
inline void InlineText1270a00::AppendText(const char* a_text, unsigned __int64 a_count)
{
    if (a_count == 0) {
        return;
    }
    const unsigned __int64 heapSize = heapCapacityEnd - heapBegin;
    const unsigned __int64 oldLength = length;
    const unsigned __int64 newLength = oldLength + a_count;
    if (heapSize == 0 && newLength <= kInlineCapacity) {
        GuardedLogEmitters1::Wrap1271ed0(this, length + a_count <= kInlineCapacity, InlineTextShared::text1acd350);
        const unsigned __int64 used = heapCapacityEnd - heapBegin;
        const unsigned __int64 capacity = used ? used - 1 : kInlineCapacity;
        unsigned __int64 room = capacity - length;
        if (a_count < room) {
            room = a_count;
        }
        CheckedCopy1274d70::Copy(inlineText + length, room, a_text, room);
        length += room;
        inlineText[length] = '\0';
        return;
    }

    InlineTextShared::Reserve1268070(this, newLength + 1, this);
    if (heapSize == 0) {
        INLINETEXT_WARN(InlineTextShared::text1acfa70);
        CheckedCopy1274d70::Copy(heapBegin, heapCapacityEnd - heapBegin, inlineText, oldLength);
        inlineText[0] = '\0';
    }
    CheckedCopy1274d70::Copy(heapBegin + oldLength, heapCapacityEnd - heapBegin - oldLength, a_text, a_count);
    heapBegin[newLength] = '\0';
    length = newLength;
}
