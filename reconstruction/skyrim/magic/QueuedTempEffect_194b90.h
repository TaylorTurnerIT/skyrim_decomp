// Source exposure: mixed (community headers; CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original reconstruction; declarations follow the community headers labelled below. NiPointer comes from unmapped/support/NiPointer.h.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// QueuedTempEffect, QueuedTempEffect::QueuedTempEffect: CRASHLOGGER_PDB(59818@2026.10.24)
// IOTask, BSTempEffect, BSTask, BSTask::DecRefCount: SYMBOLS(tesv-2013-map) STANDIN; identification at these addresses is inferred
// IncRefCount: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// NiPointer: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN; declared in unmapped/support/NiPointer.h
// refCount (BSTask, offset 08): COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// _refCount (BSTempEffect): COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// g_ioTaskCount, field0C, field10, target, ptr: GUESS(low)
#pragma once

#include "../../unmapped/support/NiPointer.h"
#include <cstddef>
#include <cstdint>
#include <intrin.h>

extern long g_ioTaskCount;

class BSTask
{
public:
    explicit BSTask(std::uint8_t a_priority) :
        refCount(0),
        field0C(0),
        field10(0)
    {
        // atomic increment of the global task counter
        _InterlockedIncrement(&g_ioTaskCount);
        field10 = (field10 & ~0xFF0000ULL) + (static_cast<std::uint64_t>(a_priority) << 16);
    }

    virtual ~BSTask();  // 00

    // Releases one reference and deletes the task when the last one goes.
    void DecRefCount()
    {
        // interlocked decrement of the reference count
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    // volatile: CommonLibSSE-po3 declares BSTask::refCount volatile at offset 08.
    volatile long refCount;  // 08
    std::uint32_t field0C;   // 0C
    std::uint64_t field10;   // 10
};
static_assert(sizeof(BSTask) == 0x18, "BSTask size");

class IOTask : public BSTask
{
public:
    explicit IOTask(std::uint8_t a_priority) :
        BSTask(a_priority)
    {
    }
    ~IOTask() override;
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();  // 00

    void IncRefCount()
    {
        // atomic increment of the reference count
        _InterlockedIncrement(&_refCount);
    }

    void DecRefCount();

    long _refCount;  // 08
};
static_assert(offsetof(BSTempEffect, _refCount) == 0x08, "BSTempEffect::_refCount offset");

class QueuedTempEffect : public IOTask
{
public:
    QueuedTempEffect(BSTempEffect* a_effect, std::uint8_t a_priority);
    ~QueuedTempEffect() override;

    NiPointer<BSTempEffect> target;  // 18
};
static_assert(offsetof(QueuedTempEffect, target) == 0x18, "QueuedTempEffect::target offset");
static_assert(sizeof(QueuedTempEffect) == 0x20, "QueuedTempEffect size");
