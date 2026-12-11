// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiSkinInstance, NiObject, NiRefObject, NiSkinData, NiSkinPartition: EXE_RTTI
// NiSkinInstance::~NiSkinInstance, skinData, skinPartition, bones, boneWorldTransforms, boneMatrices, prevBoneMatrices, lock: CRASHLOGGER_PDB(59818@2026.10.24)
// NiPointer, DeleteThis, DecRefCount: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiFree, NiAlignedFree, DeleteCriticalSection, CriticalSection, ms_totalObjects, refCount, ptr, unknown0C, unknown20, unknown38, unknown58, data: GUESS(low)
// Sibling source: momusdigital/fnv_decomp@91e1b6e src/bsmenu/debugtext_ob1_variant.cpp:1509 resembles NiPointer::~NiPointer (not opened while drafting; nothing was adapted from it; no-licence)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/bsshader/imagespaceshadermenuunpack.cpp:36 resembles NiPointer::~NiPointer (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

void NiFree(void* a_memory);
void NiAlignedFree(void* a_memory);

struct CriticalSection
{
    std::uint8_t data[0x28];  // 00
};
static_assert(sizeof(CriticalSection) == 0x28, "CriticalSection size");

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CriticalSection* a_section);

class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        // Atomic decrement of the global live-object counter.
        _InterlockedDecrement(&ms_totalObjects);
    }

    virtual void DeleteThis();  // 01

    void DecRefCount()
    {
        // Atomic decrement of the shared reference counter.
        const long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    static long ms_totalObjects;

    long          refCount;   // 08
    std::uint32_t unknown0C;  // 0C
};
static_assert(sizeof(NiRefObject) == 0x10, "NiRefObject size");

class NiObject : public NiRefObject
{
public:
    ~NiObject() override = default;
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

class NiSkinData : public NiObject
{
};

class NiSkinPartition : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* ptr;  // 00
};

class NiSkinInstance : public NiObject
{
public:
    ~NiSkinInstance() override;  // 00; compared: 0xf0a770

    NiPointer<NiSkinData>      skinData;             // 10
    NiPointer<NiSkinPartition> skinPartition;        // 18
    void*                      unknown20;            // 20
    void*                      bones;                // 28
    void*                      boneWorldTransforms;  // 30
    std::uint8_t               unknown38[0x10];      // 38
    void*                      boneMatrices;         // 48
    void*                      prevBoneMatrices;     // 50
    void*                      unknown58;            // 58
    CriticalSection            lock;                 // 60
};
static_assert(sizeof(NiSkinInstance) == 0x88, "NiSkinInstance size");
