// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x1008c40 BSGraphics::Renderer::KillWindow
// Adapted bodies: none
#include "Renderer_1008c40.h"

namespace BSGraphics
{
    // Release the swap chain, views, and associated window resources for a render window, tearing down all targets for window 0.
    void Renderer::KillWindow(std::uint32_t a_windowId)
    {
        if (!data.renderWindows[a_windowId].swapChain) {
            return;
        }

        g_rendererContext->OMSetRenderTargets(0, nullptr, nullptr);
        data.renderWindows[a_windowId].renderView->Release();
        data.renderWindows[a_windowId].resourceView->Release();
        data.renderWindows[a_windowId].renderView = nullptr;
        data.renderWindows[a_windowId].resourceView = nullptr;
        data.renderTargets[0].RTV = nullptr;
        data.renderTargets[0].SRV = nullptr;

        for (std::uint32_t i = 0; i < 16; ++i) {
            if (g_shadowState.textureAddressMode[i] != 0) {
                g_shadowState.textureAddressMode[i] = 0;
                g_shadowState.psSamplerModifiedBits |= (1u << i);
            }
            if (g_shadowState.textureFilterMode[i] != 3) {
                g_shadowState.textureFilterMode[i] = 3;
                g_shadowState.psSamplerModifiedBits |= (1u << i);
            }
            if (g_shadowState.psResourceViews[i] != nullptr) {
                g_shadowState.psResourceViews[i] = nullptr;
                g_shadowState.psResourceModifiedBits |= (1u << i);
            }
        }

        UpdateRenderTargetsAndStates(false);

        if (a_windowId == 0) {
            for (std::uint32_t i = 0; i < 116; ++i) {
                RenderTargetData& rt = data.renderTargets[i];
                if (rt.RTV) {
                    rt.RTV->Release();
                    if (rt.SRV) {
                        rt.SRV->Release();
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

            for (std::uint32_t i = 0; data.depthStencils[i].texture != nullptr && i < 12; ++i) {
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
        }

        data.renderWindows[a_windowId].swapChain->Release();
        data.renderWindows[a_windowId].swapChain = nullptr;
        DestroyWindow(data.renderWindows[a_windowId].hWnd);
    }
}
