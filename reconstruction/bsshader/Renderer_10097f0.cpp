// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x10097f0 BSGraphics::Renderer::ResizeWindow
// Adapted bodies: none
#include "Renderer_10097f0.h"

namespace BSGraphics
{
    // Synchronize the DXGI swap-chain target dimensions, fullscreen state, visibility, and z-order for a render window.
    void Renderer::ResizeWindow(std::uint32_t a_windowId, std::uint32_t, std::uint32_t, bool, bool)
    {
        RendererWindow& window = data.renderWindows[a_windowId];
        if (!window.swapChain) {
            return;
        }

        Win32Rect clientRect;
        GetClientRect(window.hWnd, &clientRect);

        bool sizeChanged = false;

        DXGI_MODE_DESC modeDesc;
        modeDesc.width = static_cast<std::uint32_t>(clientRect.right - clientRect.left);
        modeDesc.height = static_cast<std::uint32_t>(clientRect.bottom - clientRect.top);
        modeDesc.refreshRate.numerator = 0;
        modeDesc.refreshRate.denominator = 0;
        modeDesc.format = 0x1C;
        modeDesc.scaling = g_rendererData->scaleMode;
        modeDesc.scanlineOrdering = g_rendererData->scanlineOrdering;

        DXGI_SWAP_CHAIN_DESC swapChainDesc;
        window.swapChain->GetDesc(&swapChainDesc);

        if (modeDesc.width != swapChainDesc.bufferDesc.width ||
            modeDesc.height != swapChainDesc.bufferDesc.height) {
            sizeChanged = true;
        }

        std::int32_t isFullscreen = 0;
        data.renderWindows[0].swapChain->GetFullscreenState(&isFullscreen, nullptr);
        void* activeWindow = GetForegroundWindow();
        if (data.fullScreen && !isFullscreen && activeWindow == data.renderWindows[0].hWnd) {
            window.swapChain->SetFullscreenState(1, nullptr);
            sizeChanged = true;
        }

        if (sizeChanged) {
            window.swapChain->ResizeTarget(&modeDesc);
        }

        if (!IsWindowVisible(window.hWnd)) {
            ShowWindow(window.hWnd, 1);
        }

        if (!data.fullScreen) {
            SetWindowPos(window.hWnd, reinterpret_cast<void*>(static_cast<std::intptr_t>(-2)), 0, 0, 0, 0, 3);
        }
    }
}
