// Source exposure: binary-analysis (names are guesses; layout read from the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: CC0-1.0
// NiStream: EXE_RTTI
// NiStream::Functionee4480, NiStream::state, NiStream::loadedCount, NiStream::linkedCount, NiStream::postCount, NiStream::worker, NiStreamProgress, NiStreamProgress::loadFraction, NiStreamProgress::linkFraction, NiStreamWorker, NiTLargeArrayHeader, kLoadedCountUnset, g_pendingCount20cedd0, g_semaphore20cedd8: GUESS(low)
// WaitForSingleObject, kWaitInfinite, kWaitTimeout: the Windows import the listing calls and the Windows values INFINITE and WAIT_TIMEOUT, named as constants here
#pragma once

#include <cstddef>
#include <cstdint>

// Stand-in for the loader object held at the worker slot; only its deleting destructor is used.
class NiStreamWorker
{
public:
    virtual ~NiStreamWorker();
};

// Two completion ratios reported to the caller.
struct NiStreamProgress
{
    float loadFraction;
    float linkFraction;
};
static_assert(sizeof(NiStreamProgress) == 0x8, "progress pair size");

// Array header shared by the object tables of the stream; only the capacity is read here.
class NiTLargeArrayHeader
{
public:
    virtual ~NiTLargeArrayHeader();

    void* data;
    std::uint32_t capacity;
    std::uint32_t freeIdx;
    std::uint32_t size;
    std::uint32_t growthSize;
};
static_assert(sizeof(NiTLargeArrayHeader) == 0x20, "array header size");

// Value of the loaded count while nothing has been loaded yet.
constexpr std::uint32_t kLoadedCountUnset = 0xFFFFFFFFu;

// volatile: the counter is decremented with a locked instruction, so other threads update it too.
extern volatile long g_pendingCount20cedd0;
extern void* g_semaphore20cedd8;
extern "C" __declspec(dllimport) std::uint32_t __stdcall WaitForSingleObject(void* a_handle, std::uint32_t a_milliseconds);
constexpr std::uint32_t kWaitInfinite = 0xFFFFFFFFu;
constexpr std::uint32_t kWaitTimeout = 0x102u;

class NiStream
{
public:
    virtual ~NiStream();  // 00

    // Joins a finished worker when one is pending, then reports load and link progress; returns the state.
    std::uint32_t Functionee4480(NiStreamProgress* a_progress);

    // 008
    std::uint8_t unk008[0x210];
    // 218
    NiTLargeArrayHeader objects;
    // 238
    std::uint8_t unk238[0xA0];
    // 2D8
    std::uint32_t state;
    // 2DC
    std::uint8_t unk2DC[0x4];
    // 2E0
    std::uint32_t loadedCount;
    // 2E4
    std::uint32_t linkedCount;
    // 2E8
    std::uint32_t postCount;
    // 2EC
    std::uint8_t unk2EC[0x4];
    // 2F0
    NiStreamWorker* worker;
};
static_assert(offsetof(NiStream, objects) == 0x218, "objects table position");
static_assert(offsetof(NiStream, state) == 0x2D8, "state field position");
static_assert(offsetof(NiStream, worker) == 0x2F0, "worker field position");
