// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling symbol files; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSLODMultiIndexTriShape, BSMultiIndexTriShape, NiObject, NiCloningProcess: EXE_RTTI
// BSLODMultiIndexTriShape::CreateClone, AutoMemContext, lodMode, type: CRASHLOGGER_PDB(59818@2026.10.24)
// Allocate: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// uiNumPrimitivesA: SYMBOLS(fo4-pdb)
// CopyMembers, MemoryManager, g_memoryManager, g_memoryManagerGuard, InitMemoryManager, g_memoryContext_tls_0x768, kCloneContext, kDefaultLodMode, kGeometryTypeLodMultiIndex, unknown08, unknown109, unknown151: GUESS(low)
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

class BSMultiIndexTriShape
{
public:
    BSMultiIndexTriShape();
    virtual ~BSMultiIndexTriShape();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);

    void CopyMembers(BSMultiIndexTriShape* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unknown08[0x100];   // 08
    std::uint8_t lodMode;            // 108
    std::uint8_t unknown109[0x47];   // 109
    std::uint8_t type;               // 150
    std::uint8_t unknown151[0x87];   // 151
};
static_assert(sizeof(BSMultiIndexTriShape) == 0x1D8, "BSMultiIndexTriShape size");

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    static constexpr std::uint32_t kCloneContext = 0x3D;
    static constexpr std::uint8_t  kDefaultLodMode = 3;
    static constexpr std::uint8_t  kGeometryTypeLodMultiIndex = 6;

    static void* operator new(std::size_t a_size)
    {
        if (g_memoryManagerGuard != 2) {
            InitMemoryManager(&g_memoryManager, &g_memoryManagerGuard);
        }
        return g_memoryManager.Allocate(static_cast<std::uint32_t>(a_size), 0, false);
    }

    BSLODMultiIndexTriShape() :
        BSMultiIndexTriShape()
    {
        lodMode = kDefaultLodMode;
        type = kGeometryTypeLodMultiIndex;
    }

    NiObject* CreateClone(NiCloningProcess& a_cloning) override;  // compared: 0x158a470

    std::uint32_t uiNumPrimitivesA[3][2];  // 1D8
};
static_assert(sizeof(BSLODMultiIndexTriShape) == 0x1F0, "BSLODMultiIndexTriShape size");
