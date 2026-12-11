// Source exposure: mixed (the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Functionfc3450, TaskThreadfc3450, TaskManagerfc3450, event, threads, threadCount, unk00, unkA0: GUESS(low)
// SetEvent: OBSERVED; the kernel32 import
#pragma once

#include <cstdint>

extern "C" __declspec(dllimport) std::int32_t __stdcall SetEvent(void* a_event);

struct TaskThreadfc3450
{
    std::uint8_t unk00[0x50];  // 00
    void* event;               // 50
};

struct TaskManagerfc3450
{
    std::uint8_t unk00[0x98];       // 00
    TaskThreadfc3450** threads;     // 98
    std::uint8_t unkA0[0x8];        // A0, not read here
    std::uint32_t threadCount;      // A8
};

void Functionfc3450(TaskManagerfc3450* a_manager);
