// Source exposure: mixed (community declarations; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSSpinLock: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// SynchronizedMap_fc5bb0, Cursorfc5bb0, Tablefc5bb0, AutoLockfc5bb0, GetThreadCursorfc4fb0, Erasefc5c60, HashKey, table, spinLock, lock, unk00: GUESS(low)
#pragma once

#include "BSSpinLock.h"

#include <cstddef>
#include <cstdint>

// Holds the map's spin lock for a scope. The constructor is declared here and defined in another unit.
struct AutoLockfc5bb0
{
    // noexcept: the target's exception data for 0xfc5bb0 matches only with this specifier. Without it the
    // IP-to-state map has a different entry count (FuncInfo.n_ip_map). The constructor body is not reconstructed.
    explicit AutoLockfc5bb0(BSSpinLock& a_lock) noexcept;

    ~AutoLockfc5bb0()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

struct Tablefc5bb0
{
    virtual ~Tablefc5bb0();
    virtual void vfunc_1();
    virtual void vfunc_2();
    virtual void vfunc_3();
    virtual void vfunc_4();
    virtual void vfunc_5();
    virtual void vfunc_6();
    virtual void vfunc_7();
    virtual std::uint32_t HashKey(const void* a_key);
};

struct Cursorfc5bb0
{
    bool Erasefc5c60(std::uint32_t a_index, const void* a_key);

    Tablefc5bb0* table;  // 00
};

class SynchronizedMap_fc5bb0
{
public:
    Cursorfc5bb0* GetThreadCursorfc4fb0();

    bool Functionfc5bb0(const void* a_key);

    std::uint8_t unk00[0x34];  // 00
    BSSpinLock   spinLock;     // 34
};
static_assert(offsetof(SynchronizedMap_fc5bb0, spinLock) == 0x34, "SynchronizedMap_fc5bb0::spinLock offset");
