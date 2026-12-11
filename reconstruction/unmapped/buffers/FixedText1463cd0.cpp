// Source exposure: mixed (the pinned image listing; CrashLogger PDB function boundaries through NullCheckedLogForwarders.h, GuardedLogEmitters4.h).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1463cd0 FixedText1463cd0::Append
// CI hash: 0x1463cd0 ?Append@FixedText1463cd0@@QEAAXPEBD_K@Z
// Adapted bodies: none.
#include "FixedText1463cd0.h"

// guess: a logging macro; the target repeats this sequence at each use instead of calling a function.
// Logs one warning line through the console and the log sink, unless the channel filters it out.
#define FIXEDTEXT_WARN(a_message)                                                           \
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

// Appends a_count characters of a_text, keeping only what still fits.
void FixedText1463cd0::Append(const char* a_text, unsigned __int64 a_count)
{
    if (a_text) {
        AppendText(a_text, a_count);
        return;
    }
    if (a_count) {
        FIXEDTEXT_WARN(Text_1acd328);
    }
}

// Appends a_count characters of a_text; an empty run changes nothing.
// inline: a helper of Append only, not called from other files.
inline void FixedText1463cd0::AppendText(const char* a_text, unsigned __int64 a_count)
{
    if (a_count == 0) {
        return;
    }
    // guess: the shared size check, which a fixed buffer always passes because it clips the copy instead.
    GuardedLogEmitters4::Wrap1464590(this, true, InlineTextShared::text1acd350);
    unsigned __int64 room = kCapacity - length;
    if (a_count < room) {
        room = a_count;
    }
    CheckedCopy146e6c0::Copy(text + length, room, a_text, room);
    length += room;
    text[length] = '\0';
}
