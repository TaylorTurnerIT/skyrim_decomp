// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// Renderer, RendererData, ID3D11Resource, ID3D11DeviceContext, CopyResource, renderTargets: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// RendererShadowState, stateUpdateFlags, cubeMapRenderTarget, setRenderTargetMode: STANDIN COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// UpdateViewPort: CRASHLOGGER_PDB(59818@2026.10.24)
// Function10155b0, RenderTargetEntry, g_deviceContext, g_rendererData, g_shadowState, texture, textureCopy, unknown10, unknown00, unknown04, unknown38, unknown44, Unk_00, Unk_01, Unk_02, Unk_03, Unk_04, Unk_05, Unk_06, Unk_07, Unk_08, Unk_09, Unk_10, Unk_11, Unk_12, Unk_13, Unk_14, Unk_15, Unk_16, Unk_17, Unk_18, Unk_19, Unk_20, Unk_21, Unk_22, Unk_23, Unk_24, Unk_25, Unk_26, Unk_27, Unk_28, Unk_29, Unk_30, Unk_31, Unk_32, Unk_33, Unk_34, Unk_35, Unk_36, Unk_37, Unk_38, Unk_39, Unk_40, Unk_41, Unk_42, Unk_43, Unk_44, Unk_45, Unk_46: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

struct ID3D11Resource;

struct ID3D11DeviceContext
{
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
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void CopyResource(ID3D11Resource* a_dstResource, ID3D11Resource* a_srcResource);
};

struct RenderTargetEntry
{
    ID3D11Resource* texture;          // 00
    ID3D11Resource* textureCopy;      // 08
    std::uint8_t    unknown10[0x20];  // 10
};
static_assert(sizeof(RenderTargetEntry) == 0x30, "RenderTargetEntry size");

struct RendererData
{
    void UpdateViewPort(std::uint32_t a_x, std::uint32_t a_y, bool a_flag);

    std::uint8_t      unknown00[0xA58];    // 000
    RenderTargetEntry renderTargets[100];  // A58
};
static_assert(offsetof(RendererData, renderTargets) == 0xA58, "RendererData::renderTargets offset");

struct RendererShadowState
{
    std::uint32_t stateUpdateFlags;        // 00
    std::uint8_t  unknown04[0x14];         // 04
    std::int32_t  renderTargets[8];        // 18
    std::uint8_t  unknown38[0x08];         // 38
    std::int32_t  cubeMapRenderTarget;     // 40
    std::uint32_t unknown44;               // 44
    std::uint32_t setRenderTargetMode[8];  // 48
};
static_assert(offsetof(RendererShadowState, renderTargets) == 0x18, "RendererShadowState::renderTargets offset");
static_assert(offsetof(RendererShadowState, cubeMapRenderTarget) == 0x40, "RendererShadowState::cubeMapRenderTarget offset");
static_assert(offsetof(RendererShadowState, setRenderTargetMode) == 0x48, "RendererShadowState::setRenderTargetMode offset");

extern ID3D11DeviceContext* g_deviceContext;
extern RendererData         g_rendererData;
extern RendererShadowState  g_shadowState;

class Renderer
{
public:
    void Function10155b0(std::uint32_t a_slot, std::int32_t a_targetIndex, std::uint32_t a_mode, bool a_updateViewport);  // compared: 0x10155b0
};
