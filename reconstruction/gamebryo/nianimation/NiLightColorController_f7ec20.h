// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiLightColorController, NiLightColorController::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// NiPoint3InterpController, NiSingleInterpController, NiInterpController, NiTimeController, NiInterpolator: STANDIN EXE_RTTI
// NiRefObject, NiObject, NiPointer, _refCount, DeleteThis: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// interpolator, flags: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// ReleaseRef, unk08, unk0C, ptr: GUESS(low)
// Sibling source: momusdigital/fnv_decomp@91e1b6e src/bsmenu/debugtext_ob1_variant.cpp:1509 resembles NiPointer::~NiPointer (not opened while drafting; nothing was adapted from it; no-licence)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/bsshader/imagespaceshadermenuunpack.cpp:36 resembles NiPointer::~NiPointer (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <intrin.h>
#include <cstddef>
#include <cstdint>

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();  // 01

    void ReleaseRef()
    {
        // atomic decrement: the reference count is shared between threads
        if (_InterlockedExchangeAdd(&_refCount, -1) == 1) {
            DeleteThis();
        }
    }

    // volatile: updated with interlocked operations in ReleaseRef, which require volatile long*
    volatile long _refCount;  // 08
    std::uint32_t unk0C;      // 0C
};
static_assert(sizeof(NiRefObject) == 0x10, "NiRefObject size");

class NiObject : public NiRefObject
{
};

class NiInterpolator : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (ptr) {
            ptr->ReleaseRef();
        }
    }

    T* ptr;  // 00
};

class NiTimeController
{
public:
    virtual ~NiTimeController();

    std::uint8_t unk08[0x40];  // 08
};
static_assert(sizeof(NiTimeController) == 0x48, "NiTimeController size");

class NiInterpController : public NiTimeController
{
};

class NiSingleInterpController : public NiInterpController
{
protected:
    NiPointer<NiInterpolator> interpolator;  // 48
};
static_assert(sizeof(NiSingleInterpController) == 0x50, "NiSingleInterpController size");

class NiPoint3InterpController : public NiSingleInterpController
{
};

class NiLightColorController : public NiPoint3InterpController
{
public:
    ~NiLightColorController() override;

    std::uint16_t flags;  // 50
};
static_assert(sizeof(NiLightColorController) == 0x58, "NiLightColorController size");
