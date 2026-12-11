// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSScaleformExternalTexture, BSScaleformExternalTexture::SetTexture, NiRefObject, NiTexture, BSFixedString, DeleteThis, IncRefCount, DecRefCount: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSScaleformExternalTexture::ReleaseTexture, gamebryoTexture, renderTarget, filePath: CRASHLOGGER_PDB(59818@2026.10.24)
// ScaleformManager, ExternalTextureLoader, g_scaleformManager, loader, refCount, unknown0C, unknown00: GUESS(low)
// Sibling source: momusdigital/fnv_decomp@91e1b6e src/bsshader/boltshader.cpp:27 resembles NiRefObject::IncRefCount (not opened while drafting; nothing was adapted from it; no-licence)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/bsshader/distantlodshader_decls.h:21 resembles NiRefObject::IncRefCount (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

class BSScaleformExternalTexture;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        // volatile: atomic reference count modified via interlocked intrinsics
        _InterlockedIncrement(reinterpret_cast<volatile long*>(&refCount));
    }

    void DecRefCount()
    {
        // volatile: atomic reference count modified via interlocked intrinsics
        std::uint32_t count = static_cast<std::uint32_t>(_InterlockedDecrement(reinterpret_cast<volatile long*>(&refCount)));
        if (count == 0) {
            DeleteThis();
        }
    }

    std::uint32_t refCount;   // 08
    std::uint32_t unknown0C;  // 0C
};

class NiTexture : public NiRefObject
{
};

struct BSFixedString
{
    const char* data;  // 00
};
static_assert(sizeof(BSFixedString) == 0x08, "BSFixedString size");

struct ExternalTextureLoader
{
    void SetTexture(BSScaleformExternalTexture* a_texture);
};

struct ScaleformManager
{
    std::uint8_t           unknown00[0x20];  // 00
    ExternalTextureLoader* loader;           // 20
};
static_assert(offsetof(ScaleformManager, loader) == 0x20, "ScaleformManager::loader offset");

extern ScaleformManager* g_scaleformManager;

class BSScaleformExternalTexture
{
public:
    void ReleaseTexture();
    void SetTexture(NiTexture* a_texture);  // compared: 0x116f4f0

    NiTexture*    gamebryoTexture;  // 00
    std::uint32_t renderTarget;     // 08
    std::uint32_t unknown0C;        // 0C
    BSFixedString filePath;         // 10
};
static_assert(offsetof(BSScaleformExternalTexture, filePath) == 0x10, "BSScaleformExternalTexture::filePath offset");
static_assert(sizeof(BSScaleformExternalTexture) == 0x18, "BSScaleformExternalTexture size");
