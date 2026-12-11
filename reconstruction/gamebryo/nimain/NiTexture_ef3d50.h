// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiRefObject, NiObject, NiTexture, BSFixedString, name, data, prev, next: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiTexture::~NiTexture: CRASHLOGGER_PDB(59818@2026.10.24)
// CriticalSection, EnterCriticalSection, LeaveCriticalSection, g_textureListLock, g_textureListHead, g_textureListTail, ms_totalObjects, refCount, unknown0C, unknown10, unknown28, debugInfo, lockCount, recursionCount, owningThread, lockSemaphore, spinCount: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

struct CriticalSection
{
    void*         debugInfo;       // 00
    std::int32_t  lockCount;       // 08
    std::int32_t  recursionCount;  // 0C
    void*         owningThread;    // 10
    void*         lockSemaphore;   // 18
    std::uint64_t spinCount;       // 20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* a_section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* a_section);

class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        // Atomic decrement of the shared live-object counter.
        _InterlockedDecrement(&ms_totalObjects);
    }

    // volatile: required by MSVC _InterlockedDecrement intrinsic
    static volatile long ms_totalObjects;

    std::uint32_t refCount;   // 08
    std::uint32_t unknown0C;  // 0C
};
static_assert(sizeof(NiRefObject) == 0x10, "NiRefObject size");

class NiObject : public NiRefObject
{
public:
    ~NiObject() override = default;
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

class NiTexture : public NiObject
{
public:
    ~NiTexture() override;  // compared: 0xef3d50

    std::uint8_t  unknown10[0x10];  // 10
    BSFixedString name;             // 20
    std::uint8_t  unknown28[0x08];  // 28
    NiTexture*    prev;             // 30
    NiTexture*    next;             // 38
};
static_assert(offsetof(NiTexture, name) == 0x20, "name offset");
static_assert(offsetof(NiTexture, prev) == 0x30, "prev offset");
static_assert(offsetof(NiTexture, next) == 0x38, "next offset");
static_assert(sizeof(NiTexture) == 0x40, "NiTexture size");

extern CriticalSection g_textureListLock;
extern NiTexture*      g_textureListHead;
extern NiTexture*      g_textureListTail;
