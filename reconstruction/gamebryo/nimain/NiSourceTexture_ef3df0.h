// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiTexture, NiSourceTexture, rendererTexture, flags: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiSourceTexture::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererInterface, g_renderer, DestroyTexture, StreamHandle, StreamPtr, streamHandle, refCount, kRefCountStep, kRefCountMask, ptr, Unk_00, Unk_01, Unk_02, Unk_03, Unk_04, Unk_05, Unk_06, Unk_07, Unk_08, Unk_09, Unk_0A, Unk_0B, Unk_0C, Unk_0D, Unk_0E, Unk_0F, Unk_10, Unk_11, Unk_12, Unk_13, Unk_14, Unk_15, Unk_16, Unk_17, Unk_18, Unk_19, Unk_1A, Unk_1B, unknown08, unknown51: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

class RendererInterface
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void DestroyTexture(void* a_rendererTexture);  // 1C (0xE0)
};

extern RendererInterface* g_renderer;

class StreamHandle
{
public:
    static constexpr long kRefCountStep = 0x1000;
    static constexpr long kRefCountMask = static_cast<long>(0xFFFFF000u);

    virtual ~StreamHandle();

    std::uint8_t  unknown08[0x08];  // 08
    // volatile: required by MSVC _InterlockedCompareExchange intrinsic
    volatile long refCount;         // 10
};

class StreamPtr
{
public:
    ~StreamPtr()
    {
        StreamHandle* value = ptr;
        if (value) {
            long observed = value->refCount;
            long expected;
            long desired;
            do {
                expected = observed;
                desired = expected - StreamHandle::kRefCountStep;
                // Atomic compare-exchange to decrement the tagged reference count.
                observed = _InterlockedCompareExchange(&value->refCount, desired, expected);
            } while (observed != expected);
            if ((desired & StreamHandle::kRefCountMask) == 0) {
                delete value;
            }
        }
    }

    StreamHandle* ptr;  // 00
};

class NiTexture
{
public:
    virtual ~NiTexture();

    std::uint8_t unknown08[0x38];  // 08
};
static_assert(sizeof(NiTexture) == 0x40, "NiTexture size");

class NiSourceTexture : public NiTexture
{
public:
    ~NiSourceTexture() override;  // deleting destructor compared: 0xef3df0

    StreamPtr    streamHandle;     // 40
    void*        rendererTexture;  // 48
    std::uint8_t flags;            // 50
    std::uint8_t unknown51[0x07];  // 51
};
static_assert(offsetof(NiSourceTexture, streamHandle) == 0x40, "streamHandle offset");
static_assert(offsetof(NiSourceTexture, rendererTexture) == 0x48, "rendererTexture offset");
static_assert(sizeof(NiSourceTexture) == 0x58, "NiSourceTexture size");
