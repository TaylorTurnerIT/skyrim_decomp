// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGraphics, Renderer, CreateSwapChainRenderTargetView: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererWindow, RendererData, RenderTargetProperties, RenderTargetManager, State, swapChain, renderView, resourceView, renderWindows, screenWidth, screenHeight, frameBufferViewport, width, height, format, copyable: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// g_rendererData, g_device, g_state, g_renderTargetManager, g_iidID3D11Texture2D, UpdateFrameBufferProperties, unknown00, unknown24, unknown28, unknown40, unknown0D: GUESS(low)
// D3D11Guid, D3D11_TEXTURE2D_DESC, D3D11_RENDER_TARGET_VIEW_DESC, D3D11_SHADER_RESOURCE_VIEW_DESC, ID3D11Resource, ID3D11Texture2D, ID3D11RenderTargetView, ID3D11ShaderResourceView, IDXGISwapChain, ID3D11Device: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct D3D11_RENDER_TARGET_VIEW_DESC;
struct D3D11_SHADER_RESOURCE_VIEW_DESC;
struct ID3D11RenderTargetView;
struct ID3D11ShaderResourceView;

struct D3D11Guid
{
    std::uint32_t data1;
    std::uint16_t data2;
    std::uint16_t data3;
    std::uint8_t  data4[8];
};

struct D3D11_TEXTURE2D_DESC
{
    std::uint32_t width;           // 00
    std::uint32_t height;          // 04
    std::uint32_t mipLevels;       // 08
    std::uint32_t arraySize;       // 0C
    std::uint32_t format;          // 10
    std::uint32_t sampleCount;     // 14
    std::uint32_t sampleQuality;   // 18
    std::uint32_t usage;           // 1C
    std::uint32_t bindFlags;       // 20
    std::uint32_t cpuAccessFlags;  // 24
    std::uint32_t miscFlags;       // 28
};
static_assert(sizeof(D3D11_TEXTURE2D_DESC) == 0x2C, "D3D11_TEXTURE2D_DESC size");

struct ID3D11Resource
{
    virtual void          UnknownSlot0() = 0;
    virtual void          UnknownSlot1() = 0;
    virtual std::uint32_t Release() = 0;  // 02
    virtual void          UnknownSlot3() = 0;
    virtual void          UnknownSlot4() = 0;
    virtual void          UnknownSlot5() = 0;
    virtual void          UnknownSlot6() = 0;
    virtual void          UnknownSlot7() = 0;
    virtual void          UnknownSlot8() = 0;
    virtual void          UnknownSlot9() = 0;
};

struct ID3D11Texture2D : ID3D11Resource
{
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* a_desc) = 0;  // 10
};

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
    virtual long GetBuffer(std::uint32_t a_buffer, const D3D11Guid& a_riid, void** a_surface) = 0;  // 09
};

struct ID3D11Device
{
    virtual void UnknownSlot0() = 0;
    virtual void UnknownSlot1() = 0;
    virtual void UnknownSlot2() = 0;
    virtual void UnknownSlot3() = 0;
    virtual void UnknownSlot4() = 0;
    virtual void UnknownSlot5() = 0;
    virtual void UnknownSlot6() = 0;
    virtual long CreateShaderResourceView(ID3D11Resource* a_resource,
                                          const D3D11_SHADER_RESOURCE_VIEW_DESC* a_desc,
                                          ID3D11ShaderResourceView** a_srv) = 0;  // 07
    virtual void UnknownSlot8() = 0;
    virtual long CreateRenderTargetView(ID3D11Resource* a_resource,
                                        const D3D11_RENDER_TARGET_VIEW_DESC* a_desc,
                                        ID3D11RenderTargetView** a_rtv) = 0;  // 09
};

namespace BSGraphics
{
    struct RendererWindow
    {
        std::uint8_t              unknown00[0x18];  // 00
        IDXGISwapChain*           swapChain;        // 18
        std::uint32_t             unknown20;        // 20
        std::uint32_t             unknown24;        // 24
        std::uint64_t             unknown28;        // 28
        ID3D11RenderTargetView*   renderView;       // 30
        ID3D11ShaderResourceView* resourceView;     // 38
        std::uint8_t              unknown40[0x10];  // 40
    };
    static_assert(sizeof(RendererWindow) == 0x50, "RendererWindow size");
    static_assert(offsetof(RendererWindow, swapChain) == 0x18, "swapChain offset");
    static_assert(offsetof(RendererWindow, unknown28) == 0x28, "unknown28 offset");
    static_assert(offsetof(RendererWindow, renderView) == 0x30, "renderView offset");
    static_assert(offsetof(RendererWindow, resourceView) == 0x38, "resourceView offset");

    struct RendererData
    {
        std::uint8_t   unknown00[0x48];    // 00
        RendererWindow renderWindows[32];  // 48
    };
    static_assert(offsetof(RendererData, renderWindows) == 0x48, "renderWindows offset");

    struct RenderTargetProperties
    {
        std::uint32_t width;            // 00
        std::uint32_t height;           // 04
        std::uint32_t format;           // 08
        bool          copyable;         // 0C
        std::uint8_t  unknown0D[0x0F];  // 0D
    };
    static_assert(sizeof(RenderTargetProperties) == 0x1C, "RenderTargetProperties size");

    struct State
    {
        std::uint8_t  unknown00[0x24];         // 00
        std::uint32_t screenWidth;             // 24
        std::uint32_t screenHeight;            // 28
        std::uint32_t frameBufferViewport[2];  // 2C
    };
    static_assert(offsetof(State, screenWidth) == 0x24, "screenWidth offset");
    static_assert(offsetof(State, frameBufferViewport) == 0x2C, "frameBufferViewport offset");

    class RenderTargetManager
    {
    public:
        void UpdateFrameBufferProperties(const RenderTargetProperties& a_properties);
    };

    extern RendererData*        g_rendererData;
    extern ID3D11Device*        g_device;
    extern State                g_state;
    extern RenderTargetManager  g_renderTargetManager;
    extern const D3D11Guid      g_iidID3D11Texture2D;

    class Renderer
    {
    public:
        static void CreateSwapChainRenderTargetView(std::uint32_t a_windowId);
    };
}
