// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGeometry, BSTriShape, rendererData, triangleCount, vertexCount: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSTriShape::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererInterface, g_renderer, DestroyTriShape, Unk_00, Unk_01, Unk_02, Unk_03, Unk_04, unknown08, unknown140, unknown15C: GUESS(low) STANDIN
#pragma once

#include <cstdint>

class RendererInterface
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void DestroyTriShape(void* a_rendererData);  // 05 (0x28)
};

extern RendererInterface* g_renderer;

class BSGeometry
{
public:
    virtual ~BSGeometry();

    std::uint8_t unknown08[0x130];  // 008
    void*        rendererData;      // 138
    std::uint8_t unknown140[0x18];  // 140
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");

class BSTriShape : public BSGeometry
{
public:
    ~BSTriShape() override;  // deleting destructor compared: 0xef25a0

    std::uint16_t triangleCount;  // 158
    std::uint16_t vertexCount;    // 15A
    std::uint32_t unknown15C;     // 15C
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");
