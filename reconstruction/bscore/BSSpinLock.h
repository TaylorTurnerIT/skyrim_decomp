// Source exposure: mixed (community headers and the pinned image listing).
// Code origin: adapted; the Unlock body is adapted from the cited community source and the declarations are original.
// Adapted bodies: BSSpinLock::Unlock from CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/B/BSAtomic.cpp (MIT), with the interlocked operations spelled as the MSVC intrinsics and the member names changed.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSSpinLock, BSSpinLock::Lock, BSSpinLock::Unlock: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// owningThread, lockCount, a_pauses: GUESS(low) STANDIN
#pragma once

#include <cstdint>
#include <intrin.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// A recursive spin lock: the owning thread id and the number of holds.
// Include this header instead of declaring the class again in a unit. A unit that also declares
// GetCurrentThreadId must use the same unsigned long return type.
class BSSpinLock {
public:
    void Lock(std::uint32_t a_pauses = 0);

    // Unlock: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); adapted body, same structure as the community Unlock
    void Unlock()
    {
        _mm_lfence();  // load fence before the owner check, as in the community Unlock
        std::uint32_t threadID = GetCurrentThreadId();
        if (owningThread == threadID) {
            if (lockCount == 1) {
                owningThread = 0;
                _mm_mfence();  // full fence after clearing the owner, as in the community Unlock
                _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&lockCount), 0, 1);  // volatile: the interlocked intrinsics take a volatile long pointer
            } else {
                _InterlockedDecrement(reinterpret_cast<volatile long*>(&lockCount));  // volatile: the interlocked intrinsics take a volatile long pointer
            }
        }
    }

    std::uint32_t owningThread;  // 00
    std::uint32_t lockCount;     // 04
};
static_assert(sizeof(BSSpinLock) == 0x8, "BSSpinLock size");
