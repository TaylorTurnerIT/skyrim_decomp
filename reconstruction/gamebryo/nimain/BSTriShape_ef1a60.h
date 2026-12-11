// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGeometry, BSTriShape, NiObject, NiCloningProcess, rendererData, type, triangleCount, vertexCount, CreateClone: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTriShape::CreateClone, BSGeometry::CopyMembers, MemoryManager::Allocate, MemoryManager::EnsureInit: CRASHLOGGER_PDB(59818@2026.10.24)
// MemoryManager, g_memoryManager, g_memoryManagerGuard, ScopedMemContext, g_memoryContext_tls_0x768, kCloneContext, kGeometryTypeTriShape, RendererInterface, g_renderer, AddRefTriShape, DestroyTriShape, Unk_00, Unk_01, Unk_02, Unk_03, previous, unknown08, unknown140, unknown151, unknown15C: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

class NiObject;
class NiCloningProcess;

class MemoryManager
{
public:
    void  EnsureInit(std::int32_t* a_guard);
    void* Allocate(std::uint32_t a_size, std::int32_t a_alignment, bool a_alignmentRequired);
};

extern MemoryManager g_memoryManager;
extern std::int32_t  g_memoryManagerGuard;

extern __declspec(thread) std::uint32_t g_memoryContext_tls_0x768;

class ScopedMemContext
{
public:
    explicit ScopedMemContext(std::uint32_t a_context) :
        previous(g_memoryContext_tls_0x768)
    {
        g_memoryContext_tls_0x768 = a_context;
    }

    ~ScopedMemContext()
    {
        g_memoryContext_tls_0x768 = previous;
    }

private:
    std::uint32_t previous;
};

class RendererInterface
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void AddRefTriShape(void* a_rendererData);   // 04 (0x20)
    virtual void DestroyTriShape(void* a_rendererData);  // 05 (0x28)
};

extern RendererInterface* g_renderer;

class BSGeometry
{
public:
    BSGeometry();
    virtual ~BSGeometry();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);

    void CopyMembers(BSGeometry* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unknown08[0x130];  // 008
    void*        rendererData;      // 138
    std::uint8_t unknown140[0x10];  // 140
    std::uint8_t type;              // 150
    std::uint8_t unknown151[0x07];  // 151
};
static_assert(offsetof(BSGeometry, rendererData) == 0x138, "rendererData offset");
static_assert(offsetof(BSGeometry, type) == 0x150, "type offset");
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");

class BSTriShape : public BSGeometry
{
public:
    static constexpr std::uint32_t kCloneContext = 0x3D;
    static constexpr std::uint8_t  kGeometryTypeTriShape = 3;

    static void* operator new(std::size_t a_size)
    {
        if (g_memoryManagerGuard != 2) {
            g_memoryManager.EnsureInit(&g_memoryManagerGuard);
        }
        return g_memoryManager.Allocate(static_cast<std::uint32_t>(a_size), 0, false);
    }

    BSTriShape() :
        BSGeometry(),
        triangleCount(0),
        vertexCount(0)
    {
        type = kGeometryTypeTriShape;
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0xef1a60

    std::uint16_t triangleCount;  // 158
    std::uint16_t vertexCount;    // 15A
    std::uint32_t unknown15C;     // 15C
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");
