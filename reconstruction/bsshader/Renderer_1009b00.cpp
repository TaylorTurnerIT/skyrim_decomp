// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1009b00 BSGraphics::Renderer::CreateSwapChain
// Adapted bodies: none
#include "Renderer_1009b00.h"

namespace BSGraphics
{
    // Create a DXGI swap chain for the requested window in the first free render-window slot and optionally bind it as current.
    std::uint32_t Renderer::CreateSwapChain(void** a_window, bool a_setCurrent)
    {
        IDXGIDevice* dxgiDevice;
        g_device->QueryInterface(g_iidIDXGIDevice, reinterpret_cast<void**>(&dxgiDevice));

        IDXGIAdapter* dxgiAdapter;
        dxgiDevice->GetParent(g_iidIDXGIAdapter, reinterpret_cast<void**>(&dxgiAdapter));

        IDXGIFactory* dxgiFactory;
        dxgiAdapter->GetParent(g_iidIDXGIFactory, reinterpret_cast<void**>(&dxgiFactory));

        DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
        if (*a_window) {
            swapChainDesc.outputWindow = *a_window;
        } else {
            swapChainDesc.outputWindow = data.renderWindows[0].hWnd;
        }

        Win32Rect rect;
        GetClientRect(swapChainDesc.outputWindow, &rect);

        swapChainDesc.bufferDesc.width = static_cast<std::uint32_t>(rect.right);
        swapChainDesc.bufferDesc.height = static_cast<std::uint32_t>(rect.bottom);
        swapChainDesc.bufferDesc.refreshRate = data.actualRefreshRate;
        swapChainDesc.bufferCount = 2;
        swapChainDesc.windowed = !data.fullScreen;
        swapChainDesc.bufferDesc.format = 0x1C;
        swapChainDesc.bufferUsage = 0x30;
        swapChainDesc.sampleDesc.count = 1;
        swapChainDesc.sampleDesc.quality = 0;
        swapChainDesc.swapEffect = 1;
        swapChainDesc.flags = 2;

        std::uint32_t windowIndex = 0;
        for (; windowIndex < 32; ++windowIndex) {
            if (!data.renderWindows[windowIndex].swapChain) {
                if (dxgiFactory->CreateSwapChain(g_device, &swapChainDesc, &data.renderWindows[windowIndex].swapChain) >= 0) {
                    data.renderWindows[windowIndex].hWnd = *a_window;
                    GetWindowRect(*a_window, &rect);
                    data.renderWindows[windowIndex].windowWidth = rect.right - rect.left;
                    data.renderWindows[windowIndex].windowHeight = rect.bottom - rect.top;
                    break;
                }
                data.renderWindows[windowIndex].swapChain = nullptr;
            }
        }

        if (a_setCurrent) {
            g_currentRenderWindow = &data.renderWindows[windowIndex];
            CreateSwapChainRenderTargetView(windowIndex);
        }

        dxgiFactory->MakeWindowAssociation(data.renderWindows[windowIndex].hWnd, 3);
        dxgiAdapter->Release();
        dxgiFactory->Release();
        return windowIndex;
    }
}
