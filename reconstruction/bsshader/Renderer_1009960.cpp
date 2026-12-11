// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x1009960 BSGraphics::Renderer::UpdateViewPort
// Adapted bodies: none
#include "Renderer_1009960.h"

namespace BSGraphics
{
    // Recompute the shadow-state viewport from explicit dimensions or active render-target size and dynamic-resolution ratios.
    void Renderer::UpdateViewPort(std::uint32_t a_width, std::uint32_t a_height, bool a_fullResolution)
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
}
