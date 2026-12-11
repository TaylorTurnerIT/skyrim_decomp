// Source exposure: binary-analysis (names are guesses; layout read from the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names and prototypes as labelled below
// SPDX-License-Identifier: CC0-1.0
// NiStream: EXE_RTTI
// NiStream::Functionee4630, NiStream::state, NiStream::loadResult, NiStream::worker, NiStreamWorker, NiStreamWorker::~NiStreamWorker, Functioneaffc0, g_pendingCount20cedd0, g_semaphore20cedd8: GUESS(low)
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

// Out-of-line routine that finishes the worker's pending operation.
void Functioneaffc0(NiStreamWorker* a_worker);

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

    // Waits for the worker, drops it and returns the load result flag.
    bool Functionee4630();

    // 008
    std::uint8_t unk008[0x2D0];
    // 2D8
    std::uint32_t state;
    // 2DC
    bool loadResult;
    // 2DD
    std::uint8_t unk2DD[0x13];
    // 2F0
    NiStreamWorker* worker;
};
static_assert(offsetof(NiStream, state) == 0x2D8, "state field position");
static_assert(offsetof(NiStream, worker) == 0x2F0, "worker field position");
