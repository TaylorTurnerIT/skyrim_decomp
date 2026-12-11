// Source exposure: mixed (symbol files; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: CC0-1.0
// BSTaskThread: SYMBOLS(fo4-pdb)
// BSTaskThread::~BSTaskThread: SYMBOLS(tesv-2013-map); identification at this address is inferred
// BSThread, BSThread::~BSThread: STANDIN CRASHLOGGER_PDB(59818@2026.10.24)
// CloseHandle: OBSERVED; the kernel32 import
// taskEvent, pauseSemaphore, unk08, unk60: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

void operator delete(void* a_ptr, std::size_t a_size) noexcept;

extern "C" __declspec(dllimport) std::int32_t __stdcall CloseHandle(void* a_object);

// Partial stand-in, open R1 work: only the members that the including units use. Bases and layout beyond the named members are guesses.
class BSThread
{
public:
    virtual ~BSThread();

    std::uint8_t unk08[0x48];  // 08
};
static_assert(sizeof(BSThread) == 0x50, "BSThread size");

// Partial stand-in, open R1 work: only the members that the including units use. Bases and layout beyond the named members are guesses.
class BSTaskThread : public BSThread
{
public:
    ~BSTaskThread() override;

    void* taskEvent;          // 50
    void* pauseSemaphore;     // 58
    std::uint8_t unk60[0x8];  // 60, contents unknown
};
static_assert(offsetof(BSTaskThread, taskEvent) == 0x50, "BSTaskThread::taskEvent offset");
static_assert(offsetof(BSTaskThread, pauseSemaphore) == 0x58, "BSTaskThread::pauseSemaphore offset");
static_assert(sizeof(BSTaskThread) == 0x68, "BSTaskThread size");
