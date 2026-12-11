// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiObjectNET, NiExtraData, BSReadWriteLock, BSWriteLockGuard, extra, extraDataSize, AddExtraData, SetExtraDataSize, DeleteExtraData, RemoveExtraDataAt, GetExtraDataSize, LockForWrite, UnlockForWrite: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// MoveExtraDataFrom, g_extraDataLock, lock, unknown00: GUESS(low) STANDIN
// Adapted bodies: none known. The origin check reports NiObjectNET::RemoveExtraDataAt as similar to CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiObjectNET.cpp:253 (MIT); that file was not opened while drafting and nothing was adapted from it.
#pragma once

#include <cstdint>

class NiExtraData;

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
    bool AddExtraData(NiExtraData* a_extra);
    void SetExtraDataSize(std::uint16_t a_size);
    void DeleteExtraData(std::uint16_t a_index);

    bool RemoveExtraDataAt(std::uint16_t a_index)
    {
        BSWriteLockGuard locker(g_extraDataLock);
        if (a_index < extraDataSize) {
            DeleteExtraData(a_index);
            return true;
        }
        return false;
    }

    std::uint16_t GetExtraDataSize() const { return extraDataSize; }
    void          MoveExtraDataFrom(NiObjectNET* a_other);  // compared: 0xeeb980

    std::uint8_t  unknown00[0x20];  // 00
    NiExtraData** extra;            // 20
    std::uint16_t extraDataSize;    // 28
};

