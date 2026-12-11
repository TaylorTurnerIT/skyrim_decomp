// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSGraphics, Renderer, ResizeWindow: CRASHLOGGER_PDB(59818@2026.10.24)
// RendererWindow, RendererData, hWnd, swapChain, scaleMode, scanlineOrdering, fullScreen, renderWindows, data: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Win32Rect, DXGI_RATIONAL, DXGI_MODE_DESC, DXGI_SAMPLE_DESC, DXGI_SWAP_CHAIN_DESC, IDXGIOutput, IDXGISwapChain, g_rendererData, unknown00, unknown08, unknown1C, unknown20, unknown21: GUESS(low) STANDIN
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
    virtual long SetFullscreenState(std::int32_t a_fullscreen, IDXGIOutput* a_target) = 0;       // 10
    virtual long GetFullscreenState(std::int32_t* a_fullscreen, IDXGIOutput** a_target) = 0;     // 11
    virtual long GetDesc(DXGI_SWAP_CHAIN_DESC* a_desc) = 0;                                      // 12
    virtual void UnknownSlot13() = 0;
    virtual long ResizeTarget(const DXGI_MODE_DESC* a_newTargetParameters) = 0;                  // 14
};

extern "C"
{
    __declspec(dllimport) std::int32_t __stdcall GetClientRect(void* a_hWnd, Win32Rect* a_rect);
    __declspec(dllimport) void* __stdcall GetForegroundWindow();
    __declspec(dllimport) std::int32_t __stdcall IsWindowVisible(void* a_hWnd);
    __declspec(dllimport) std::int32_t __stdcall ShowWindow(void* a_hWnd, std::int32_t a_cmdShow);
    __declspec(dllimport) std::int32_t __stdcall SetWindowPos(void* a_hWnd, void* a_hWndInsertAfter,
                                                              std::int32_t a_x, std::int32_t a_y,
                                                              std::int32_t a_cx, std::int32_t a_cy,
                                                              std::uint32_t a_flags);
}

namespace BSGraphics
{
    struct RendererWindow
    {
        void*           hWnd;             // 00
        std::uint8_t    unknown08[0x10];  // 08
        IDXGISwapChain* swapChain;        // 18
        std::uint8_t    unknown20[0x30];  // 20
    };
    static_assert(sizeof(RendererWindow) == 0x50, "RendererWindow size");
    static_assert(offsetof(RendererWindow, swapChain) == 0x18, "swapChain offset");

    struct RendererData
    {
        std::uint8_t   unknown00[0x14];    // 00
        std::uint32_t  scaleMode;          // 14
        std::uint32_t  scanlineOrdering;   // 18
        std::uint32_t  unknown1C;          // 1C
        bool           fullScreen;         // 20
        std::uint8_t   unknown21[0x27];    // 21
        RendererWindow renderWindows[32];  // 48
    };
    static_assert(offsetof(RendererData, scaleMode) == 0x14, "scaleMode offset");
    static_assert(offsetof(RendererData, scanlineOrdering) == 0x18, "scanlineOrdering offset");
    static_assert(offsetof(RendererData, fullScreen) == 0x20, "fullScreen offset");
    static_assert(offsetof(RendererData, renderWindows) == 0x48, "renderWindows offset");

    extern RendererData* g_rendererData;

    class Renderer
    {
    public:
        void ResizeWindow(std::uint32_t a_windowId, std::uint32_t a_width, std::uint32_t a_height,
                          bool a_fullscreen, bool a_borderless);

        std::uint8_t unknown00[0x10];  // 00
        RendererData data;             // 10
    };
    static_assert(offsetof(Renderer, data) == 0x10, "Renderer::data offset");
}
