// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSMultiIndexTriShape, BSTriShape: EXE_RTTI
// BSMultiIndexTriShape::dtor_deleting, altIndexBuffer, additionalShaderProperty: CRASHLOGGER_PDB(59818@2026.10.24)
// BSGraphics, IndexBuffer, BSGraphics::Renderer, NiRefObject, NiPointer, BSShaderProperty, DeleteThis, DecRefCount: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSGraphics::Renderer::ReleaseIndexBuffer, BSGraphics::renderer, refCount, ptr, unknown08, unknown0C, unknown168, unknown1B8: GUESS(low)
// Sibling source: momusdigital/fnv_decomp@91e1b6e include/NiRefObject_inline.h:32 resembles NiRefObject::DecRefCount (not opened while drafting; nothing was adapted from it; no-licence)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/bssystem/archive.cpp:7827 resembles NiRefObject::DecRefCount (not opened while drafting; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/fnv_decomp@91e1b6e src/bsmenu/debugtext_ob1_variant.cpp:1509 resembles NiPointer::~NiPointer (not opened while drafting; nothing was adapted from it; no-licence)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/bsshader/imagespaceshadermenuunpack.cpp:36 resembles NiPointer::~NiPointer (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

namespace BSGraphics
{
    class IndexBuffer;

    class Renderer
    {
    public:
        void ReleaseIndexBuffer(IndexBuffer* a_buffer);
    };

    extern Renderer renderer;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();     // 00
    virtual void DeleteThis();  // 01

    void DecRefCount()
    {
        // Atomic decrement of the shared reference counter.
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    long          refCount;   // 08
    std::uint32_t unknown0C;  // 0C
};

class BSShaderProperty : public NiRefObject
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

class BSTriShape
{
public:
    virtual ~BSTriShape();  // 00

    std::uint8_t unknown08[0x158];  // 08
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSMultiIndexTriShape : public BSTriShape
{
public:
    ~BSMultiIndexTriShape() override;  // 00; deleting dtor compared: 0x1575500

    BSGraphics::IndexBuffer*    altIndexBuffer;            // 160
    std::uint8_t                unknown168[0x48];          // 168
    NiPointer<BSShaderProperty> additionalShaderProperty;  // 1B0
    std::uint8_t                unknown1B8[0x20];          // 1B8
};
static_assert(sizeof(BSMultiIndexTriShape) == 0x1D8, "BSMultiIndexTriShape size");
