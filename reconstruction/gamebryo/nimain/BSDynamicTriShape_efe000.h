// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSDynamicTriShape, BSTriShape, rendererData, dynamicData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSDynamicTriShape::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// NiFree, RendererInterface, g_renderer, DestroyDynamicTriShape, Unk_00, Unk_01, Unk_02, Unk_03, Unk_04, Unk_05, Unk_06, Unk_07, Unk_08, Unk_09, Unk_0A, unknown08, unknown140, unknown168: GUESS(low) STANDIN
#pragma once

#include <cstdint>

void NiFree(void* a_ptr);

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
    virtual void DestroyDynamicTriShape(void* a_rendererData);  // 0B (0x58)
};

extern RendererInterface* g_renderer;

class BSTriShape
{
public:
    virtual ~BSTriShape();

    std::uint8_t unknown08[0x130];  // 008
    void*        rendererData;      // 138
    std::uint8_t unknown140[0x20];  // 140
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSDynamicTriShape : public BSTriShape
{
public:
    ~BSDynamicTriShape() override;  // compared: 0xefe000 (scalar deleting destructor)

    void*        dynamicData;       // 160
    std::uint8_t unknown168[0x18];  // 168
};
static_assert(sizeof(BSDynamicTriShape) == 0x180, "BSDynamicTriShape size");
