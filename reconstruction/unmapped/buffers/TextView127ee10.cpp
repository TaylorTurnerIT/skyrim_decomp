// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x127ee10 TextView127ee10::TextView127ee10
// CI hash: 0x127ee10 ??0TextView127ee10@@QEAA@PEBD_K@Z
// Adapted bodies: none.
#include "TextView127ee10.h"

#include <intrin.h>

// __debugbreak: the toolchain's own <intrin.h>
TextView127ee10::TextView127ee10(const char* a_data, unsigned __int64 a_size) :
    data(a_data),
    size(a_size)
{
    // guess: an assertion macro; the line number is the one the image passes.
    if (a_data && a_size == 0 &&
        TextViewShared::ReportFailure128e9d0(TextViewShared::text1acd488, TextViewShared::text1acd460,
                                             TextViewShared::text1acd3e0, 107)) {
        // the debugger break the assertion asks for when the report returns true
        __debugbreak();
    }
}
