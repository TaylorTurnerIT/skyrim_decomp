// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// BSGraphics, Renderer, KillWindow, UpdateRenderTargetsAndStates: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererWindow, RenderTargetData, DepthStencilData, RendererData, hWnd, swapChain, renderView, resourceView, texture, textureCopy, RTV, SRV, SRVCopy, UAV, views, readOnlyViews, depthSRV, stencilSRV, renderWindows, renderTargets, depthStencils, data: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// RendererShadowState: STANDIN COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// IUnknown, IDXGISwapChain, ID3D11Texture2D, ID3D11RenderTargetView, ID3D11ShaderResourceView, ID3D11DepthStencilView, ID3D11UnorderedAccessView, ID3D11DeviceContext, g_rendererContext, g_shadowState, psResourceModifiedBits, psSamplerModifiedBits, textureAddressMode, textureFilterMode, psResourceViews, unknown00, unknown08, unknown0C, unknown20, unknown40, unknown13C: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct IUnknown
{
    virtual void          UnknownSlot0() = 0;
    virtual void          UnknownSlot1() = 0;
    virtual std::uint32_t Release() = 0;  // 02
};

struct IDXGISwapChain : IUnknown {};
struct ID3D11Texture2D : IUnknown {};
struct ID3D11RenderTargetView : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
struct ID3D11DepthStencilView : IUnknown {};
struct ID3D11UnorderedAccessView : IUnknown {};

struct ID3D11DeviceContext
{
    virtual void UnknownSlot0() = 0;
    virtual void UnknownSlot1() = 0;
    virtual void UnknownSlot2() = 0;
    virtual void UnknownSlot3() = 0;
    virtual void UnknownSlot4() = 0;
    virtual void UnknownSlot5() = 0;
    virtual void UnknownSlot6() = 0;
    virtual void UnknownSlot7() = 0;
    virtual void UnknownSlot8() = 0;
    virtual void UnknownSlot9() = 0;
    virtual void UnknownSlot10() = 0;
    virtual void UnknownSlot11() = 0;
    virtual void UnknownSlot12() = 0;
    virtual void UnknownSlot13() = 0;
    virtual void UnknownSlot14() = 0;
    virtual void UnknownSlot15() = 0;
    virtual void UnknownSlot16() = 0;
    virtual void UnknownSlot17() = 0;
    virtual void UnknownSlot18() = 0;
    virtual void UnknownSlot19() = 0;
    virtual void UnknownSlot20() = 0;
    virtual void UnknownSlot21() = 0;
    virtual void UnknownSlot22() = 0;
    virtual void UnknownSlot23() = 0;
    virtual void UnknownSlot24() = 0;
    virtual void UnknownSlot25() = 0;
    virtual void UnknownSlot26() = 0;
    virtual void UnknownSlot27() = 0;
    virtual void UnknownSlot28() = 0;
    virtual void UnknownSlot29() = 0;
    virtual void UnknownSlot30() = 0;
    virtual void UnknownSlot31() = 0;
    virtual void UnknownSlot32() = 0;
    virtual void OMSetRenderTargets(std::uint32_t a_numViews,
                                    ID3D11RenderTargetView* const* a_renderTargetViews,
                                    ID3D11DepthStencilView* a_depthStencilView) = 0;  // 33
};

extern "C"
{
    __declspec(dllimport) std::int32_t __stdcall DestroyWindow(void* a_hWnd);
}

namespace BSGraphics
{
    struct RendererWindow
    {
        void*                     hWnd;             // 00
        std::uint8_t              unknown08[0x10];  // 08
        IDXGISwapChain*           swapChain;        // 18
        std::uint8_t              unknown20[0x10];  // 20
        ID3D11RenderTargetView*   renderView;       // 30
        ID3D11ShaderResourceView* resourceView;     // 38
        std::uint8_t              unknown40[0x10];  // 40
    };
    static_assert(sizeof(RendererWindow) == 0x50, "RendererWindow size");
    static_assert(offsetof(RendererWindow, swapChain) == 0x18, "swapChain offset");
    static_assert(offsetof(RendererWindow, renderView) == 0x30, "renderView offset");
    static_assert(offsetof(RendererWindow, resourceView) == 0x38, "resourceView offset");

    struct RenderTargetData
    {
        ID3D11Texture2D*           texture;      // 00
        ID3D11Texture2D*           textureCopy;  // 08
        ID3D11RenderTargetView*    RTV;          // 10
        ID3D11ShaderResourceView*  SRV;          // 18
        ID3D11ShaderResourceView*  SRVCopy;      // 20
        ID3D11UnorderedAccessView* UAV;          // 28
    };
    static_assert(sizeof(RenderTargetData) == 0x30, "RenderTargetData size");

    struct DepthStencilData
    {
        ID3D11Texture2D*          texture;           // 00
        ID3D11DepthStencilView*   views[8];          // 08
        ID3D11DepthStencilView*   readOnlyViews[8];  // 48
        ID3D11ShaderResourceView* depthSRV;          // 88
        ID3D11ShaderResourceView* stencilSRV;        // 90
    };
    static_assert(sizeof(DepthStencilData) == 0x98, "DepthStencilData size");
    static_assert(offsetof(DepthStencilData, readOnlyViews) == 0x48, "readOnlyViews offset");
    static_assert(offsetof(DepthStencilData, depthSRV) == 0x88, "depthSRV offset");
    static_assert(offsetof(DepthStencilData, stencilSRV) == 0x90, "stencilSRV offset");

    struct RendererData
    {
        std::uint8_t     unknown00[0x48];     // 0000
        RendererWindow   renderWindows[32];   // 0048
        RenderTargetData renderTargets[116];  // 0A48
        DepthStencilData depthStencils[12];   // 2008
    };
    static_assert(offsetof(RendererData, renderWindows) == 0x0048, "renderWindows offset");
    static_assert(offsetof(RendererData, renderTargets) == 0x0A48, "renderTargets offset");
    static_assert(offsetof(RendererData, depthStencils) == 0x2008, "depthStencils offset");

    struct RendererShadowState
    {
        std::uint32_t             unknown00;               // 000
        std::uint32_t             psResourceModifiedBits;  // 004
        std::uint32_t             psSamplerModifiedBits;   // 008
        std::uint8_t              unknown0C[0xB0];         // 00C
        std::uint32_t             textureAddressMode[16];  // 0BC
        std::uint32_t             textureFilterMode[16];   // 0FC
        std::uint32_t             unknown13C;              // 13C
        ID3D11ShaderResourceView* psResourceViews[16];     // 140
    };
    static_assert(offsetof(RendererShadowState, psResourceModifiedBits) == 0x004, "psResourceModifiedBits offset");
    static_assert(offsetof(RendererShadowState, psSamplerModifiedBits) == 0x008, "psSamplerModifiedBits offset");
    static_assert(offsetof(RendererShadowState, textureAddressMode) == 0x0BC, "textureAddressMode offset");
    static_assert(offsetof(RendererShadowState, textureFilterMode) == 0x0FC, "textureFilterMode offset");
    static_assert(offsetof(RendererShadowState, psResourceViews) == 0x140, "psResourceViews offset");

    extern ID3D11DeviceContext* g_rendererContext;
    extern RendererShadowState  g_shadowState;

    class Renderer
    {
    public:
        void KillWindow(std::uint32_t a_windowId);
        void UpdateRenderTargetsAndStates(bool a_force);

        std::uint8_t unknown00[0x10];  // 00
        RendererData data;             // 10
    };
    static_assert(offsetof(Renderer, data) == 0x10, "Renderer::data offset");
}
