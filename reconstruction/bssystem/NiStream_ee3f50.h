// Source exposure: mixed (community declarations; names are guesses; layout read from the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiStream: EXE_RTTI
// NiStream::objectSizes, NiStream::topObjects, NiStream::fixedStrings: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiStream::Functionee3f50, NiStreamArray, NiStreamArray::data, NiStreamArray::capacity, NiStreamArray::freeIdx, NiStreamArray::size, NiStreamArray::growthSize, g_streamLock331c580, Functionee9c10: GUESS(low)
// CRITICAL_SECTION, EnterCriticalSection, LeaveCriticalSection: the two Windows imports the listing calls and the Windows type they take
#pragma once

#include <cstddef>
#include <cstdint>

#include "../bscore/BSFixedString.h"

// Growable table header shared by the stream's four tables; the element type is only a pointer here.
template <class T>
class NiStreamArray
{
public:
    virtual ~NiStreamArray();

    // 08
    T* data;
    // 10
    std::uint32_t capacity;
    // 14
    std::uint32_t freeIdx;
    // 18
    std::uint32_t size;
    // 1C
    std::uint32_t growthSize;
};
static_assert(sizeof(NiStreamArray<void*>) == 0x20, "table header size");

// The stream's global lock, a Windows critical section.
struct CRITICAL_SECTION;
extern CRITICAL_SECTION g_streamLock331c580;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* a_section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* a_section);

// Out-of-line routine that clears the table passed to it.
void Functionee9c10(NiStreamArray<void*>* a_table);

class NiStream
{
public:
    virtual ~NiStream();  // 00

    // Empties the string, size and object tables of the stream while holding the global lock.
    void Functionee3f50();

    // 008
    std::uint8_t unk008[0x230];
    // 238
    NiStreamArray<std::uint32_t> objectSizes;
    // 258
    NiStreamArray<void*> topObjects;
    // 278
    NiStreamArray<BSFixedString> fixedStrings;
};
static_assert(offsetof(NiStream, objectSizes) == 0x238, "size table position");
static_assert(offsetof(NiStream, fixedStrings) == 0x278, "string table position");
