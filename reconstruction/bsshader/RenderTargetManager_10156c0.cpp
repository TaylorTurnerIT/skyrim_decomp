// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x10156c0 BSGraphics::RenderTargetManager::SetCubeMapRenderTarget
// Adapted bodies: none
#include "RenderTargetManager_10156c0.h"

namespace BSGraphics
{
    // Update shadow state for the selected cube map render target and optionally refresh the viewport.
    void RenderTargetManager::SetCubeMapRenderTarget(std::uint32_t a_target, std::uint32_t a_mode, std::uint32_t a_view, bool a_updateViewport)
    {
        if (g_shadowState.cubeMapRenderTarget != a_target ||
            g_shadowState.setCubeMapRenderTargetMode != a_mode ||
            g_shadowState.cubeMapRenderTargetView != a_view) {
            g_shadowState.stateUpdateFlags |= DIRTY_RENDERTARGET;
            g_shadowState.cubeMapRenderTarget = a_target;
            g_shadowState.cubeMapRenderTargetView = a_view;
            g_shadowState.setCubeMapRenderTargetMode = a_mode;
        }
        if (a_updateViewport) {
            g_renderer.UpdateViewPort(0, 0, false);
        }
        g_shadowState.cubeMapRenderTarget = a_target;
    }
}
