// Source exposure: mixed (community headers; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; NiPointer comes from unmapped/support/NiPointer.h.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// QueuedHelmet, QueuedHelmet::dtor_deleting, BipedAnim: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// NiAVObject, NiPointer, DecRefCount: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT) STANDIN
// FaceGenNode, RefPtrStandIn, unk2E0, unk308, unk310, unk460, unk5B0, refCount, ptr, unk04: GUESS(low) STANDIN
#pragma once

#include "QueuedReference.h"

#include "../unmapped/support/NiPointer.h"
#include <cstddef>
#include <cstdint>
#include <intrin.h>

void operator delete(void* a_ptr, std::size_t a_size) noexcept;

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class NiAVObject
{
public:
    void DecRefCount();
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class FaceGenNode
{
public:
    void DecRefCount();
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BipedAnim
{
public:
    ~BipedAnim();

    void DecRefCount()
    {
        // atomic decrement; the object deletes itself at zero
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long         refCount;       // 0000
    std::uint8_t unk04[0x2774];  // 0004
};
static_assert(sizeof(BipedAnim) == 0x2778, "BipedAnim size");

template <class T>
class RefPtrStandIn
{
public:
    ~RefPtrStandIn()
    {
        T* old = ptr;
        if (old) {
            old->DecRefCount();
        }
    }

    T* ptr;  // 00
};

class QueuedHelmet : public QueuedReference
{
public:
    ~QueuedHelmet() override;

    std::uint8_t                 unk2E0[0x28];  // 2E0
    RefPtrStandIn<BipedAnim>      unk308;        // 308
    NiPointer<NiAVObject>        unk310[42];    // 310
    NiPointer<FaceGenNode> unk460[42];    // 460
    std::uint8_t                 unk5B0[0x08];  // 5B0
};
static_assert(offsetof(QueuedHelmet, unk308) == 0x308, "unk308 offset");
static_assert(offsetof(QueuedHelmet, unk310) == 0x310, "unk310 offset");
static_assert(offsetof(QueuedHelmet, unk460) == 0x460, "unk460 offset");
static_assert(sizeof(QueuedHelmet) == 0x5B8, "QueuedHelmet size");
