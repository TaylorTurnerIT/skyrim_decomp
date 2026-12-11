// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSMultiIndexTriShape, BSTriShape, NiObject, NiRefObject, NiPointer, DeleteThis, NiCloningProcess, NiColorA, BSShaderProperty, BSGraphics, IndexBuffer, Renderer, CreateClone, type, altIndexBuffer, altPrimCount, additionalShaderProperty, useAdditionalTriList, materialParams, red, green, blue, alpha: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSMultiIndexTriShape::CreateClone, BSTriShape::CopyMembers: CRASHLOGGER_PDB(59818@2026.10.24)
// kCloneContext, kGeometryTypeMultiIndexTriShape, BSGraphics::renderer, AddRefIndexBuffer, ReleaseIndexBuffer, CopyMembers, refCount, ptr, unknown08, unknown0C, unknown10, unknown151, unknown16C, unknown1B9, unknown1CC: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

#include "bscore/AutoMemContext.h"
#include "bscore/MemoryManager.h"

class NiCloningProcess;

class NiRefObject
{
public:
    virtual ~NiRefObject();     // 00
    virtual void DeleteThis();  // 01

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
    NiPointer() :
        ptr(nullptr)
    {}

    NiPointer& operator=(T* a_object)
    {
        T* const old = ptr;
        if (old != a_object) {
            ptr = a_object;
            if (old) {
                // Atomic decrement of the shared reference counter across threads.
                const long count = _InterlockedDecrement(&old->refCount);
                if (count == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }

    ~NiPointer()
    {
        if (ptr) {
            // Atomic decrement of the shared reference counter across threads.
            const long count = _InterlockedDecrement(&ptr->refCount);
            if (count == 0) {
                ptr->DeleteThis();
            }
        }
    }

    T* ptr;  // 00
};

namespace BSGraphics
{
    class IndexBuffer;

    class Renderer
    {
    public:
        void AddRefIndexBuffer(IndexBuffer* a_buffer);
        void ReleaseIndexBuffer(IndexBuffer* a_buffer);
    };

    extern Renderer renderer;
}

struct NiColorA
{
    NiColorA() :
        red(0.0f),
        green(0.0f),
        blue(0.0f),
        alpha(0.0f)
    {}

    float red;    // 00
    float green;  // 04
    float blue;   // 08
    float alpha;  // 0C
};
static_assert(sizeof(NiColorA) == 0x10, "NiColorA size");

class NiObject
{
public:
    virtual ~NiObject();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);

    std::uint8_t unknown08[0x08];  // 008
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

class BSTriShape : public NiObject
{
public:
    BSTriShape();
    ~BSTriShape() override;

    void CopyMembers(BSTriShape* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unknown10[0x140];  // 010
    std::uint8_t type;              // 150
    std::uint8_t unknown151[0x0F];  // 151
};
static_assert(offsetof(BSTriShape, type) == 0x150, "BSTriShape type offset");
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSMultiIndexTriShape : public BSTriShape
{
public:
    static constexpr std::uint32_t kCloneContext = 0x3D;
    static constexpr std::uint8_t  kGeometryTypeMultiIndexTriShape = 7;

    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    // Default-construct a multi-index tri-shape with cleared alternate buffer and shader state.
    BSMultiIndexTriShape() :
        BSTriShape(),
        altIndexBuffer(nullptr),
        useAdditionalTriList(0)
    {
        additionalShaderProperty = nullptr;
        type = kGeometryTypeMultiIndexTriShape;
    }

    // Copy base tri-shape members and alternate index-buffer state into the cloned destination.
    void CopyMembers(BSMultiIndexTriShape* a_dest, NiCloningProcess& a_cloning)
    {
        BSTriShape::CopyMembers(a_dest, a_cloning);

        if (a_dest->altIndexBuffer) {
            BSGraphics::renderer.ReleaseIndexBuffer(a_dest->altIndexBuffer);
        }
        if (altIndexBuffer) {
            BSGraphics::renderer.AddRefIndexBuffer(altIndexBuffer);
        }
        a_dest->altIndexBuffer = altIndexBuffer;
        a_dest->altPrimCount = altPrimCount;
        a_dest->materialParams = materialParams;
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0x1574e40

    BSGraphics::IndexBuffer*    altIndexBuffer;            // 160
    std::uint32_t               altPrimCount;              // 168
    std::uint8_t                unknown16C[0x44];          // 16C
    NiPointer<BSShaderProperty> additionalShaderProperty;  // 1B0
    std::uint8_t                useAdditionalTriList;      // 1B8
    std::uint8_t                unknown1B9[0x03];          // 1B9
    NiColorA                    materialParams;            // 1BC
    std::uint8_t                unknown1CC[0x0C];          // 1CC
};
static_assert(offsetof(BSMultiIndexTriShape, altIndexBuffer) == 0x160, "altIndexBuffer offset");
static_assert(offsetof(BSMultiIndexTriShape, altPrimCount) == 0x168, "altPrimCount offset");
static_assert(offsetof(BSMultiIndexTriShape, additionalShaderProperty) == 0x1B0, "additionalShaderProperty offset");
static_assert(offsetof(BSMultiIndexTriShape, useAdditionalTriList) == 0x1B8, "useAdditionalTriList offset");
static_assert(offsetof(BSMultiIndexTriShape, materialParams) == 0x1BC, "materialParams offset");
static_assert(sizeof(BSMultiIndexTriShape) == 0x1D8, "BSMultiIndexTriShape size");
