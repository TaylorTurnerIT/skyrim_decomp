// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// InlineTextShared, Reserve1268070, text1acd350, text1acfa70, a_heap, a_size, a_owner: GUESS(low) STANDIN; the owner of these is unknown
// Adapted bodies: none.
#pragma once

// What every InlineText<rva> unit refers to besides the log functions and its own copy helper.
struct InlineTextShared
{
    // Separate function at its own address: makes the heap block hold at least a_size characters.
    static void Reserve1268070(void* a_heap, unsigned __int64 a_size, void* a_owner);

    // Message texts in the program's read-only data: the in-place size check and the move to the heap.
    static const char text1acd350[];
    static const char text1acfa70[];
};
