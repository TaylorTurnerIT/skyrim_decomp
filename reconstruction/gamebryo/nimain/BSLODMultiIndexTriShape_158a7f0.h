// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSLODMultiIndexTriShape, BSGeometry, BSShaderProperty, BSFadeNode, NiCullingProcess: EXE_RTTI
// BSLODMultiIndexTriShape::OnVisible_141330760, BSLODMultiIndexTriShape::HasDrawableLOD, BSGeometry::OnVisible, shaderProperty, fadeNode, AutoMemContext: CRASHLOGGER_PDB(59818@2026.10.24)
// unk152, unk153: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// g_memoryContext_tls_0x768, kCullContext, kSingleLevelFlag, kLodLevelMask, kLodStateMask, kLodStateSkipSecond, unknown00, unknown08, unknown130: GUESS(low)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/f3staging/f3blk_005e0000_o2.cpp:27019 resembles AutoMemContext::AutoMemContext (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstddef>
#include <cstdint>

class NiCullingProcess;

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

class BSFadeNode
{
public:
    std::uint8_t unknown00[0x152];  // 00
    std::uint8_t unk152;            // 152
    std::uint8_t unk153;            // 153
};

class BSShaderProperty
{
public:
    std::uint8_t unknown00[0x60];  // 00
    BSFadeNode*  fadeNode;         // 60
};

class BSGeometry
{
public:
    virtual void OnVisible(NiCullingProcess& a_process, std::uint32_t a_extra);

    std::uint8_t      unknown08[0x120];  // 08
    BSShaderProperty* shaderProperty;    // 128
    std::uint8_t      unknown130[0x28];  // 130
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");

class BSLODMultiIndexTriShape : public BSGeometry
{
public:
    static constexpr std::uint32_t kCullContext = 0x43;
    static constexpr std::uint32_t kSingleLevelFlag = 0x80;
    static constexpr std::uint32_t kLodLevelMask = 0x0F;
    static constexpr std::uint8_t  kLodStateMask = 0x70;
    static constexpr std::uint8_t  kLodStateSkipSecond = 0x20;

    bool HasDrawableLOD(std::uint32_t a_lod1, std::uint32_t a_lod2, std::uint32_t a_segment, bool a_checkSecond);
    void OnVisible_141330760(NiCullingProcess& a_process, std::uint32_t a_extra);  // compared: 0x158a7f0
};
