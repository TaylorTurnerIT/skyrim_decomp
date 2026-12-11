// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1012480 BSGraphics::Renderer::CreateSwapChainRenderTargetView
// Adapted bodies: none
#include "Renderer_1012480.h"

namespace BSGraphics
{
    // Acquire the swap-chain back buffer for a window, build its render-target and shader-resource views, and refresh framebuffer dimensions.
    void Renderer::CreateSwapChainRenderTargetView(std::uint32_t a_windowId)
    {
        ID3D11Texture2D* backBuffer;
        g_rendererData->renderWindows[a_windowId].swapChain->GetBuffer(
            0, g_iidID3D11Texture2D, reinterpret_cast<void**>(&backBuffer));

        g_device->CreateRenderTargetView(
            backBuffer, nullptr, &g_rendererData->renderWindows[a_windowId].renderView);
        g_device->CreateShaderResourceView(
            backBuffer, nullptr, &g_rendererData->renderWindows[a_windowId].resourceView);

        D3D11_TEXTURE2D_DESC desc;
        backBuffer->GetDesc(&desc);

        std::uint32_t width = desc.width;
        std::uint32_t height = desc.height;
        if (a_windowId < 2) {
            g_state.screenWidth = width;
            g_state.screenHeight = height;
            g_state.frameBufferViewport[0] = width;
            g_state.frameBufferViewport[1] = height;
        } else {
            if (width > g_state.screenWidth) {
                g_state.screenWidth = width;
            }
            if (height > g_state.screenHeight) {
                g_state.screenHeight = height;
            }
        }

        RenderTargetProperties properties;
        properties.height = height;
        properties.width = width;
        properties.copyable = false;
        properties.format = 0x1C;
        g_renderTargetManager.UpdateFrameBufferProperties(properties);

        g_rendererData->renderWindows[a_windowId].unknown28 = 0;
        backBuffer->Release();
    }
}
