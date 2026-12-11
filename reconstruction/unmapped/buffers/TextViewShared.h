// Source exposure: binary-analysis (the pinned image listing).
// Code origin: original reconstruction written from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// TextViewShared, ReportFailure128e9d0, text1acd3e0, text1acd460, text1acd488, a_expression, a_file, a_function, a_line: GUESS(low) STANDIN; the owner of these is unknown
// Adapted bodies: none.
#pragma once

// What every TextView<rva> unit refers to: the assertion report and its texts.
struct TextViewShared
{
    // Separate function at its own address: reports a failed assertion; true asks the caller to break into a debugger.
    static bool ReportFailure128e9d0(const char* a_expression, const char* a_file, const char* a_function, int a_line);

    // Texts in the program's read-only data that the assertion passes as its three text arguments.
    static const char text1acd3e0[];
    static const char text1acd460[];
    static const char text1acd488[];
};
