// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSMeshLODTriShape, BSTriShape, NiObject, NiCloningProcess: EXE_RTTI
// BSMeshLODTriShape::CreateClone, AutoMemContext, lodTriangleCounts, lodMode, type: CRASHLOGGER_PDB(59818@2026.10.24)
// Allocate: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// CopyMembers, MemoryManager, g_memoryManager, g_memoryManagerGuard, InitMemoryManager, g_memoryContext_tls_0x768, kCloneContext, kDefaultLodMode, kGeometryTypeMeshLod, unknown08, unknown109, unknown151, unknown16C: GUESS(low)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/f3staging/f3blk_005e0000_o2.cpp:27019 resembles AutoMemContext::AutoMemContext (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstddef>
#include <cstdint>

class NiCloningProcess;
class NiObject;

class MemoryManager
{
public:
    void* Allocate(std::uint32_t a_size, std::int32_t a_alignment, bool a_alignmentRequired);
};
extern MemoryManager g_memoryManager;
extern std::int32_t  g_memoryManagerGuard;
void InitMemoryManager(MemoryManager* a_manager, std::int32_t* a_guard);

extern __declspec(thread) std::uint32_t g_memoryContext_tls_0x768;

class AutoMemContext
{
public:
    explicit AutoMemContext(std::uint32_t a_context) :
        previous(g_memoryContext_tls_0x768)
    {
        g_memoryContext_tls_0x768 = a_context;
    }

    ~AutoMemContext()
    {
        g_memoryContext_tls_0x768 = previous;
    }

private:
    std::uint32_t previous;
};

class BSTriShape
{
public:
    BSTriShape();
    virtual ~BSTriShape();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);

    void CopyMembers(BSTriShape* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unknown08[0x100];  // 08
    std::uint8_t lodMode;           // 108
    std::uint8_t unknown109[0x47];  // 109
    std::uint8_t type;              // 150
    std::uint8_t unknown151[0xF];   // 151
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSMeshLODTriShape : public BSTriShape
{
public:
    static constexpr std::uint32_t kCloneContext = 0x3D;
    static constexpr std::uint8_t  kDefaultLodMode = 3;
    static constexpr std::uint8_t  kGeometryTypeMeshLod = 5;

    static void* operator new(std::size_t a_size)
    {
        if (g_memoryManagerGuard != 2) {
            InitMemoryManager(&g_memoryManager, &g_memoryManagerGuard);
        }
        return g_memoryManager.Allocate(static_cast<std::uint32_t>(a_size), 0, false);
    }

    BSMeshLODTriShape() :
        BSTriShape()
    {
        lodMode = kDefaultLodMode;
        type = kGeometryTypeMeshLod;
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0x156f970

    std::uint32_t lodTriangleCounts[3];  // 160
    std::uint32_t unknown16C;            // 16C
};
static_assert(sizeof(BSMeshLODTriShape) == 0x170, "BSMeshLODTriShape size");
