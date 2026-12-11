// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// BSGraphics, Renderer, WindowSizeChanged, CreateSwapChainRenderTargetView, UpdateViewPort: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererWindow, RendererData, RenderTargetData, DepthStencilData, RenderTargetManager, State, hWnd, windowWidth, windowHeight, swapChain, renderView, resourceView, isNotWindowed, renderWindows, renderTargets, depthStencils, texture, textureCopy, RTV, SRV, SRVCopy, UAV, views, readOnlyViews, depthSRV, stencilSRV, data: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// RendererShadowState: STANDIN COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// Win32Rect, IUnknown, ID3D11Texture2D, ID3D11RenderTargetView, ID3D11ShaderResourceView, ID3D11UnorderedAccessView, ID3D11DepthStencilView, IDXGIOutput, IDXGISwapChain, ID3D11DeviceContext, NiRectFloat, Viewport, ResetState, GetCubeMapWidth, GetCubeMapHeight, GetRenderTargetWidth, GetRenderTargetHeight, g_rendererContext, g_windowSizeChangedCallback, g_state, g_renderTargetManager, g_shadowState, unorderedAccessView, dynamicResScaleX, dynamicResScaleY, dynamicResDisabled, dirtyStateFlags, activeCubeMapTarget, viewport, normalizedViewport, topLeftX, topLeftY, width, height, left, right, top, bottom, unknown00, unknown04, unknown08, unknown20, unknown40, unknown44, unknown80, unknown11C: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct Win32Rect
{
    std::int32_t left;    // 00
    std::int32_t top;     // 04
    std::int32_t right;   // 08
    std::int32_t bottom;  // 0C
};
static_assert(sizeof(Win32Rect) == 0x10, "Win32Rect size");

struct IUnknown
{
    virtual void          UnknownSlot0() = 0;  // 00
    virtual void          UnknownSlot1() = 0;  // 01
    virtual std::uint32_t Release() = 0;       // 02
};

struct ID3D11Texture2D : IUnknown {};
struct ID3D11RenderTargetView : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
struct ID3D11UnorderedAccessView : IUnknown {};
struct ID3D11DepthStencilView : IUnknown {};
struct IDXGIOutput;

struct IDXGISwapChain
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
    virtual long GetFullscreenState(std::int32_t* a_fullscreen, IDXGIOutput** a_target) = 0;  // 11
    virtual void UnknownSlot12() = 0;
    virtual long ResizeBuffers(std::uint32_t a_bufferCount, std::uint32_t a_width, std::uint32_t a_height,
                               std::uint32_t a_newFormat, std::uint32_t a_swapChainFlags) = 0;  // 13
};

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
    virtual void UnknownSlot33() = 0;
    virtual void UnknownSlot34() = 0;
    virtual void UnknownSlot35() = 0;
    virtual void UnknownSlot36() = 0;
    virtual void UnknownSlot37() = 0;
    virtual void UnknownSlot38() = 0;
    virtual void UnknownSlot39() = 0;
    virtual void UnknownSlot40() = 0;
    virtual void UnknownSlot41() = 0;
    virtual void UnknownSlot42() = 0;
    virtual void UnknownSlot43() = 0;
    virtual void UnknownSlot44() = 0;
    virtual void UnknownSlot45() = 0;
    virtual void UnknownSlot46() = 0;
    virtual void UnknownSlot47() = 0;
    virtual void UnknownSlot48() = 0;
    virtual void UnknownSlot49() = 0;
    virtual void UnknownSlot50() = 0;
    virtual void UnknownSlot51() = 0;
    virtual void UnknownSlot52() = 0;
    virtual void UnknownSlot53() = 0;
    virtual void UnknownSlot54() = 0;
    virtual void UnknownSlot55() = 0;
    virtual void UnknownSlot56() = 0;
    virtual void UnknownSlot57() = 0;
    virtual void UnknownSlot58() = 0;
    virtual void UnknownSlot59() = 0;
    virtual void UnknownSlot60() = 0;
    virtual void UnknownSlot61() = 0;
    virtual void UnknownSlot62() = 0;
    virtual void UnknownSlot63() = 0;
    virtual void UnknownSlot64() = 0;
    virtual void UnknownSlot65() = 0;
    virtual void UnknownSlot66() = 0;
    virtual void UnknownSlot67() = 0;
    virtual void UnknownSlot68() = 0;
    virtual void UnknownSlot69() = 0;
    virtual void UnknownSlot70() = 0;
    virtual void UnknownSlot71() = 0;
    virtual void UnknownSlot72() = 0;
    virtual void UnknownSlot73() = 0;
    virtual void UnknownSlot74() = 0;
    virtual void UnknownSlot75() = 0;
    virtual void UnknownSlot76() = 0;
    virtual void UnknownSlot77() = 0;
    virtual void UnknownSlot78() = 0;
    virtual void UnknownSlot79() = 0;
    virtual void UnknownSlot80() = 0;
    virtual void UnknownSlot81() = 0;
    virtual void UnknownSlot82() = 0;
    virtual void UnknownSlot83() = 0;
    virtual void UnknownSlot84() = 0;
    virtual void UnknownSlot85() = 0;
    virtual void UnknownSlot86() = 0;
    virtual void UnknownSlot87() = 0;
    virtual void UnknownSlot88() = 0;
    virtual void UnknownSlot89() = 0;
    virtual void UnknownSlot90() = 0;
    virtual void UnknownSlot91() = 0;
    virtual void UnknownSlot92() = 0;
    virtual void UnknownSlot93() = 0;
    virtual void UnknownSlot94() = 0;
    virtual void UnknownSlot95() = 0;
    virtual void UnknownSlot96() = 0;
    virtual void UnknownSlot97() = 0;
    virtual void UnknownSlot98() = 0;
    virtual void UnknownSlot99() = 0;
    virtual void UnknownSlot100() = 0;
    virtual void UnknownSlot101() = 0;
    virtual void UnknownSlot102() = 0;
    virtual void UnknownSlot103() = 0;
    virtual void UnknownSlot104() = 0;
    virtual void UnknownSlot105() = 0;
    virtual void UnknownSlot106() = 0;
    virtual void UnknownSlot107() = 0;
    virtual void UnknownSlot108() = 0;
    virtual void UnknownSlot109() = 0;
    virtual void ClearState() = 0;  // 110
    virtual void Flush() = 0;       // 111
};

extern "C"
{
    __declspec(dllimport) std::int32_t __stdcall GetClientRect(void* a_hWnd, Win32Rect* a_rect);
}

namespace BSGraphics
{
    struct NiRectFloat
    {
        float left;    // 00
        float right;   // 04
        float top;     // 08
        float bottom;  // 0C
    };
    static_assert(sizeof(NiRectFloat) == 0x10, "NiRectFloat size");

    struct Viewport
    {
        float topLeftX;  // 00
        float topLeftY;  // 04
        float width;     // 08
        float height;    // 0C
    };
    static_assert(sizeof(Viewport) == 0x10, "Viewport size");

    struct State
    {
        std::uint8_t  unknown00[0x114];    // 000
        float         dynamicResScaleX;    // 114
        float         dynamicResScaleY;    // 118
        std::uint8_t  unknown11C[0x0C];    // 11C
        std::uint32_t dynamicResDisabled;  // 128
    };
    static_assert(offsetof(State, dynamicResScaleX) == 0x114, "dynamicResScaleX offset");
    static_assert(offsetof(State, dynamicResScaleY) == 0x118, "dynamicResScaleY offset");
    static_assert(offsetof(State, dynamicResDisabled) == 0x128, "dynamicResDisabled offset");

    struct RendererShadowState
    {
        void ResetState();

        std::uint32_t dirtyStateFlags;      // 000
        std::uint8_t  unknown04[0x3C];      // 004
        std::int32_t  activeCubeMapTarget;  // 040
        std::uint8_t  unknown44[0x2C];      // 044
        Viewport      viewport;             // 070
        std::uint8_t  unknown80[0x530];     // 080
        NiRectFloat   normalizedViewport;   // 5B0
    };
    static_assert(offsetof(RendererShadowState, activeCubeMapTarget) == 0x40, "activeCubeMapTarget offset");
    static_assert(offsetof(RendererShadowState, viewport) == 0x70, "viewport offset");
    static_assert(offsetof(RendererShadowState, normalizedViewport) == 0x5B0, "normalizedViewport offset");

    class RenderTargetManager
    {
    public:
        std::uint32_t GetCubeMapWidth();
        std::uint32_t GetCubeMapHeight();
        std::uint32_t GetRenderTargetWidth();
        std::uint32_t GetRenderTargetHeight();
    };

    struct RendererWindow
    {
        void*                      hWnd;                 // 00
        std::uint8_t               unknown08[0x08];      // 08
        std::int32_t               windowWidth;          // 10
        std::int32_t               windowHeight;         // 14
        IDXGISwapChain*            swapChain;            // 18
        std::uint8_t               unknown20[0x10];      // 20
        ID3D11RenderTargetView*    renderView;           // 30
        ID3D11ShaderResourceView*  resourceView;         // 38
        std::uint64_t              unknown40;            // 40
        ID3D11UnorderedAccessView* unorderedAccessView;  // 48
    };
    static_assert(sizeof(RendererWindow) == 0x50, "RendererWindow size");
    static_assert(offsetof(RendererWindow, windowWidth) == 0x10, "windowWidth offset");
    static_assert(offsetof(RendererWindow, windowHeight) == 0x14, "windowHeight offset");
    static_assert(offsetof(RendererWindow, swapChain) == 0x18, "swapChain offset");
    static_assert(offsetof(RendererWindow, renderView) == 0x30, "renderView offset");
    static_assert(offsetof(RendererWindow, resourceView) == 0x38, "resourceView offset");
    static_assert(offsetof(RendererWindow, unorderedAccessView) == 0x48, "unorderedAccessView offset");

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

    struct RendererData
    {
        std::uint8_t     unknown00[0x1C];     // 0000
        std::int32_t     isNotWindowed;       // 001C
        std::uint8_t     unknown20[0x28];     // 0020
        RendererWindow   renderWindows[32];   // 0048
        RenderTargetData renderTargets[116];  // 0A48
        DepthStencilData depthStencils[12];   // 2008
    };
    static_assert(offsetof(RendererData, isNotWindowed) == 0x001C, "isNotWindowed offset");
    static_assert(offsetof(RendererData, renderWindows) == 0x0048, "renderWindows offset");
    static_assert(offsetof(RendererData, renderTargets) == 0x0A48, "renderTargets offset");
    static_assert(offsetof(RendererData, depthStencils) == 0x2008, "depthStencils offset");

    extern ID3D11DeviceContext* g_rendererContext;
    extern void (*g_windowSizeChangedCallback)();
    extern State                g_state;
    extern RenderTargetManager  g_renderTargetManager;
    extern RendererShadowState  g_shadowState;

    class Renderer
    {
    public:
        static void CreateSwapChainRenderTargetView(std::uint32_t a_windowId);

        // Recompute the shadow-state viewport from explicit dimensions or active render-target size and dynamic-resolution ratios.
        void UpdateViewPort(std::uint32_t a_width, std::uint32_t a_height, bool a_fullResolution)
        {
            float scaleX = 1.0f;
            float scaleY = 1.0f;
            float width;
            float height;

            if (a_width != 0) {
                width = static_cast<float>(a_width);
                height = static_cast<float>(a_height);
            } else {
                if (!a_fullResolution) {
                    if (g_state.dynamicResDisabled != 0) {
                        scaleX = 1.0f;
                        scaleY = 1.0f;
                    } else {
                        scaleX = g_state.dynamicResScaleX;
                        scaleY = g_state.dynamicResScaleY;
                    }
                }

                if (g_shadowState.activeCubeMapTarget != -1) {
                    width = static_cast<float>(g_renderTargetManager.GetCubeMapWidth());
                    height = static_cast<float>(g_renderTargetManager.GetCubeMapHeight());
                } else {
                    width = static_cast<float>(g_renderTargetManager.GetRenderTargetWidth());
                    height = static_cast<float>(g_renderTargetManager.GetRenderTargetHeight());
                }
            }

            g_shadowState.dirtyStateFlags |= 2u;
            g_shadowState.viewport.topLeftX = g_shadowState.normalizedViewport.left * width;
            g_shadowState.viewport.topLeftY = (1.0f - g_shadowState.normalizedViewport.top) * height;
            g_shadowState.viewport.width = (g_shadowState.normalizedViewport.right - g_shadowState.normalizedViewport.left) * width * scaleX;
            g_shadowState.viewport.height = (g_shadowState.normalizedViewport.top - g_shadowState.normalizedViewport.bottom) * height * scaleY;
        }

        void WindowSizeChanged(std::uint32_t a_windowId);

        std::uint8_t unknown00[0x10];  // 00
        RendererData data;             // 10
    };
    static_assert(offsetof(Renderer, data) == 0x10, "Renderer::data offset");
}
