// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiObjectNET, BSReadWriteLock, BSWriteLockGuard, extraDataSize, RemoveExtraDataAt, DeleteExtraData, LockForWrite, UnlockForWrite: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// g_extraDataLock, lock, unknown00: GUESS(low) STANDIN
#pragma once

#include <cstdint>

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockForWrite();
};

extern BSReadWriteLock g_extraDataLock;

class BSWriteLockGuard
{
public:
    explicit BSWriteLockGuard(BSReadWriteLock& a_lock) :
        lock(&a_lock)
    {
        lock->LockForWrite();
    }

    ~BSWriteLockGuard()
    {
        lock->UnlockForWrite();
    }

private:
    BSReadWriteLock* lock;
};

class NiObjectNET
{
public:
    void DeleteExtraData(std::uint16_t a_index);
    bool RemoveExtraDataAt(std::uint16_t a_extraDataIndex);  // compared: 0xeeb080

    std::uint8_t  unknown00[0x28];  // 00
    std::uint16_t extraDataSize;    // 28
};

