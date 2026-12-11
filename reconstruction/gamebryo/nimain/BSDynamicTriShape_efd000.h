// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSDynamicTriShape, BSTriShape, BSGeometry, NiObject, NiCloningProcess, BSSpinLock, CreateClone, rendererData, type, triangleCount, vertexCount, dynamicData, lock, dataSize, frameCount: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSDynamicTriShape::CreateClone, BSGeometry::CopyMembers, BSTriShape::BSTriShape: CRASHLOGGER_PDB(59818@2026.10.24)
// kCloneContext, kGeometryTypeDynamicTriShape, RendererInterface, g_renderer, AddRefDynamicTriShape, DestroyDynamicTriShape, ResizeDynamicData, NiMalloc, NiFree, owningThread, lockCount, Slot00, Slot01, Slot02, Slot03, Slot04, Slot05, Slot06, Slot07, Slot08, Slot09, unknown08, unknown10, unknown140, unknown151, unknown15C, unknown178, unknown17C: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/AutoMemContext.h"
#include "bscore/MemoryManager.h"

class NiCloningProcess;

void* NiMalloc(std::uint32_t a_size);
void  NiFree(void* a_ptr);

struct BSSpinLock
{
    BSSpinLock() :
        owningThread(0),
        lockCount(0)
    {}

    std::uint32_t owningThread;  // 00
    std::uint32_t lockCount;     // 04
};

class RendererInterface
{
public:
    virtual void Slot00();                                  // 00
    virtual void Slot01();                                  // 01
    virtual void Slot02();                                  // 02
    virtual void Slot03();                                  // 03
    virtual void Slot04();                                  // 04
    virtual void Slot05();                                  // 05
    virtual void Slot06();                                  // 06
    virtual void Slot07();                                  // 07
    virtual void Slot08();                                  // 08
    virtual void Slot09();                                  // 09
    virtual void AddRefDynamicTriShape(void* a_rendererData);   // 0A (0x50)
    virtual void DestroyDynamicTriShape(void* a_rendererData);  // 0B (0x58)
};

extern RendererInterface* g_renderer;

class NiObject
{
public:
    virtual ~NiObject();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);

    std::uint8_t unknown08[0x08];  // 008
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

class BSGeometry : public NiObject
{
public:
    ~BSGeometry() override;

    void CopyMembers(BSGeometry* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unknown10[0x128];  // 010
    void*        rendererData;      // 138
    std::uint8_t unknown140[0x10];  // 140
    std::uint8_t type;              // 150
    std::uint8_t unknown151[0x07];  // 151
};
static_assert(offsetof(BSGeometry, rendererData) == 0x138, "BSGeometry rendererData offset");
static_assert(offsetof(BSGeometry, type) == 0x150, "BSGeometry type offset");
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");

class BSTriShape : public BSGeometry
{
public:
    BSTriShape();
    ~BSTriShape() override;

    std::uint16_t triangleCount;  // 158
    std::uint16_t vertexCount;    // 15A
    std::uint32_t unknown15C;     // 15C
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSDynamicTriShape : public BSTriShape
{
public:
    static constexpr std::uint32_t kCloneContext = 0x3D;
    static constexpr std::uint8_t  kGeometryTypeDynamicTriShape = 4;

    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    BSDynamicTriShape() :
        BSTriShape(),
        dynamicData(nullptr),
        lock(),
        dataSize(0),
        frameCount(0)
    {
        type = kGeometryTypeDynamicTriShape;
    }

    void ResizeDynamicData(std::uint32_t a_size)
    {
        if (a_size != dataSize) {
            NiFree(dynamicData);
            dynamicData = NiMalloc(a_size);
            dataSize = a_size;
        }
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0xefd000

    void*         dynamicData;  // 160
    BSSpinLock    lock;         // 168
    std::uint32_t dataSize;     // 170
    std::uint32_t frameCount;   // 174
    std::uint32_t unknown178;   // 178
    std::uint32_t unknown17C;   // 17C
};
static_assert(sizeof(BSDynamicTriShape) == 0x180, "BSDynamicTriShape size");
