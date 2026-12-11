// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x1009360 BSGraphics::Renderer::WindowSizeChanged
// Adapted bodies: none
#include "Renderer_1009360.h"

namespace BSGraphics
{
    // Tear down window views, render targets, and depth stencils on resize or fullscreen change, resize swap-chain buffers, and rebuild targets and viewport state.
    void Renderer::WindowSizeChanged(std::uint32_t a_windowId)
    {
        if (!data.renderWindows[a_windowId].swapChain) {
            return;
        }

        Win32Rect clientRect;
        GetClientRect(data.renderWindows[a_windowId].hWnd, &clientRect);
        std::int32_t width = clientRect.right - clientRect.left;
        std::int32_t height = clientRect.bottom - clientRect.top;

        std::int32_t isFullscreen = 0;
        data.renderWindows[a_windowId].swapChain->GetFullscreenState(&isFullscreen, nullptr);

        if (height <= 0) {
            return;
        }

        if (isFullscreen == data.isNotWindowed &&
            width == data.renderWindows[a_windowId].windowWidth &&
            height == data.renderWindows[a_windowId].windowHeight) {
            return;
        }

        g_rendererContext->ClearState();
        g_rendererContext->Flush();
        g_shadowState.ResetState();

        data.renderWindows[a_windowId].renderView->Release();
        if (data.renderWindows[a_windowId].resourceView) {
            data.renderWindows[a_windowId].resourceView->Release();
        }
        if (data.renderWindows[a_windowId].unorderedAccessView) {
            data.renderWindows[a_windowId].unorderedAccessView->Release();
        }
        data.renderWindows[a_windowId].unorderedAccessView = nullptr;
        data.renderWindows[a_windowId].renderView = nullptr;
        data.renderWindows[a_windowId].resourceView = nullptr;

        data.renderTargets[0].RTV = nullptr;
        data.renderTargets[0].SRV = nullptr;
        data.renderTargets[0].UAV = nullptr;

        for (std::uint32_t i = 0; i < 116; ++i) {
            RenderTargetData& rt = data.renderTargets[i];
            if (rt.RTV) {
                rt.RTV->Release();
                rt.RTV = nullptr;
                if (rt.SRV) {
                    rt.SRV->Release();
                    rt.SRV = nullptr;
                }
                if (rt.texture) {
                    rt.texture->Release();
                }
                rt.RTV = nullptr;
                rt.SRV = nullptr;
                rt.texture = nullptr;
                if (rt.textureCopy) {
                    rt.textureCopy->Release();
                    if (rt.SRVCopy) {
                        rt.SRVCopy->Release();
                    }
                    rt.textureCopy = nullptr;
                    rt.SRVCopy = nullptr;
                }
            }
        }

        for (std::uint32_t i = 0; data.depthStencils[i].texture && i < 12; ++i) {
            DepthStencilData& ds = data.depthStencils[i];
            if (ds.texture) {
                ds.texture->Release();
                ds.texture = nullptr;
            }
            if (ds.depthSRV) {
                ds.depthSRV->Release();
                ds.depthSRV = nullptr;
            }
            if (ds.stencilSRV) {
                ds.stencilSRV->Release();
                ds.stencilSRV = nullptr;
            }
            for (std::uint32_t j = 0; j < 8; ++j) {
                if (ds.views[j]) {
                    ds.views[j]->Release();
                    ds.views[j] = nullptr;
                }
                if (ds.readOnlyViews[j]) {
                    ds.readOnlyViews[j]->Release();
                    ds.readOnlyViews[j] = nullptr;
                }
            }
        }

        g_rendererContext->Flush();
        data.renderWindows[a_windowId].swapChain->ResizeBuffers(0, 0, 0, 0, 2);
        CreateSwapChainRenderTargetView(a_windowId);

        if (g_windowSizeChangedCallback) {
            g_windowSizeChangedCallback();
        }

        data.renderTargets[0].RTV = data.renderWindows[0].renderView;
        data.renderTargets[0].SRV = data.renderWindows[0].resourceView;
        data.renderTargets[0].UAV = data.renderWindows[0].unorderedAccessView;

        UpdateViewPort(0, 0, false);
        g_shadowState.ResetState();

        data.isNotWindowed = isFullscreen;
        data.renderWindows[a_windowId].windowWidth = width;
        data.renderWindows[a_windowId].windowHeight = height;
    }
}
