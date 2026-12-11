// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGraphics, Renderer, CreateSwapChain, CreateSwapChainRenderTargetView: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererWindow, RendererData, hWnd, windowWidth, windowHeight, swapChain, actualRefreshRate, fullScreen, renderWindows, data: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// D3D11Guid, Win32Rect, DXGI_RATIONAL, DXGI_MODE_DESC, DXGI_SAMPLE_DESC, DXGI_SWAP_CHAIN_DESC, IUnknown, IDXGIObject, IDXGIDevice, IDXGIAdapter, IDXGIFactory, IDXGISwapChain, ID3D11Device, g_device, g_currentRenderWindow, g_iidIDXGIDevice, g_iidIDXGIAdapter, g_iidIDXGIFactory, unknown00, unknown08, unknown14, unknown20, unknown21: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct D3D11Guid
{
    std::uint32_t data1;
    std::uint16_t data2;
    std::uint16_t data3;
    std::uint8_t  data4[8];
};

struct Win32Rect
{
    std::int32_t left;    // 00
    std::int32_t top;     // 04
    std::int32_t right;   // 08
    std::int32_t bottom;  // 0C
};
static_assert(sizeof(Win32Rect) == 0x10, "Win32Rect size");

struct DXGI_RATIONAL
{
    std::uint32_t numerator;    // 00
    std::uint32_t denominator;  // 04
};
static_assert(sizeof(DXGI_RATIONAL) == 0x08, "DXGI_RATIONAL size");

struct DXGI_MODE_DESC
{
    std::uint32_t width;             // 00
    std::uint32_t height;            // 04
    DXGI_RATIONAL refreshRate;       // 08
    std::uint32_t format;            // 10
    std::uint32_t scanlineOrdering;  // 14
    std::uint32_t scaling;           // 18
};
static_assert(sizeof(DXGI_MODE_DESC) == 0x1C, "DXGI_MODE_DESC size");

struct DXGI_SAMPLE_DESC
{
    std::uint32_t count;    // 00
    std::uint32_t quality;  // 04
};
static_assert(sizeof(DXGI_SAMPLE_DESC) == 0x08, "DXGI_SAMPLE_DESC size");

struct DXGI_SWAP_CHAIN_DESC
{
    DXGI_MODE_DESC   bufferDesc;    // 00
    DXGI_SAMPLE_DESC sampleDesc;    // 1C
    std::uint32_t    bufferUsage;   // 24
    std::uint32_t    bufferCount;   // 28
    void*            outputWindow;  // 30
    std::int32_t     windowed;      // 38
    std::uint32_t    swapEffect;    // 3C
    std::uint32_t    flags;         // 40
};
static_assert(sizeof(DXGI_SWAP_CHAIN_DESC) == 0x48, "DXGI_SWAP_CHAIN_DESC size");

struct IDXGISwapChain;

struct IUnknown
{
    virtual long          QueryInterface(const D3D11Guid& a_riid, void** a_object) = 0;  // 00
    virtual std::uint32_t AddRef() = 0;                                                  // 01
    virtual std::uint32_t Release() = 0;                                                 // 02
};

struct IDXGIObject : IUnknown
{
    virtual void UnknownSlot3() = 0;
    virtual void UnknownSlot4() = 0;
    virtual void UnknownSlot5() = 0;
    virtual long GetParent(const D3D11Guid& a_riid, void** a_parent) = 0;  // 06
};

struct IDXGIDevice : IDXGIObject {};
struct IDXGIAdapter : IDXGIObject {};
struct ID3D11Device : IUnknown {};

struct IDXGIFactory : IDXGIObject
{
    virtual void UnknownSlot7() = 0;
    virtual long MakeWindowAssociation(void* a_windowHandle, std::uint32_t a_flags) = 0;  // 08
    virtual void UnknownSlot9() = 0;
    virtual long CreateSwapChain(IUnknown* a_device, DXGI_SWAP_CHAIN_DESC* a_desc,
                                 IDXGISwapChain** a_swapChain) = 0;  // 10
};

extern "C"
{
    __declspec(dllimport) std::int32_t __stdcall GetClientRect(void* a_hWnd, Win32Rect* a_rect);
    __declspec(dllimport) std::int32_t __stdcall GetWindowRect(void* a_hWnd, Win32Rect* a_rect);
}

namespace BSGraphics
{
    struct RendererWindow
    {
        void*           hWnd;             // 00
        std::uint8_t    unknown08[0x08];  // 08
        std::int32_t    windowWidth;      // 10
        std::int32_t    windowHeight;     // 14
        IDXGISwapChain* swapChain;        // 18
        std::uint8_t    unknown20[0x30];  // 20
    };
    static_assert(sizeof(RendererWindow) == 0x50, "RendererWindow size");
    static_assert(offsetof(RendererWindow, windowWidth) == 0x10, "windowWidth offset");
    static_assert(offsetof(RendererWindow, windowHeight) == 0x14, "windowHeight offset");
    static_assert(offsetof(RendererWindow, swapChain) == 0x18, "swapChain offset");

    struct RendererData
    {
        std::uint8_t   unknown00[0x0C];    // 00
        DXGI_RATIONAL  actualRefreshRate;  // 0C
        std::uint8_t   unknown14[0x0C];    // 14
        bool           fullScreen;         // 20
        std::uint8_t   unknown21[0x27];    // 21
        RendererWindow renderWindows[32];  // 48
    };
    static_assert(offsetof(RendererData, actualRefreshRate) == 0x0C, "actualRefreshRate offset");
    static_assert(offsetof(RendererData, fullScreen) == 0x20, "fullScreen offset");
    static_assert(offsetof(RendererData, renderWindows) == 0x48, "renderWindows offset");

    extern ID3D11Device*    g_device;
    extern RendererWindow*  g_currentRenderWindow;
    extern const D3D11Guid  g_iidIDXGIDevice;
    extern const D3D11Guid  g_iidIDXGIAdapter;
    extern const D3D11Guid  g_iidIDXGIFactory;

    class Renderer
    {
    public:
        static void   CreateSwapChainRenderTargetView(std::uint32_t a_windowId);
        std::uint32_t CreateSwapChain(void** a_window, bool a_setCurrent);

        std::uint8_t unknown00[0x10];  // 00
        RendererData data;             // 10
    };
    static_assert(offsetof(Renderer, data) == 0x10, "Renderer::data offset");
}
