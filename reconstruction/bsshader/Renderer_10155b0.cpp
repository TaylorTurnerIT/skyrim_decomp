// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x10155b0 Renderer::Function10155b0
// Adapted bodies: none
#include "Renderer_10155b0.h"

// Bind a render target slot in shadow state, optionally copying its backup texture and updating the viewport.
void Renderer::Function10155b0(std::uint32_t a_slot, std::int32_t a_targetIndex, std::uint32_t a_mode, bool a_updateViewport)
{
    if (a_mode == 5) {
        a_mode = 3;
        g_deviceContext->CopyResource(
            g_rendererData.renderTargets[a_targetIndex].textureCopy,
            g_rendererData.renderTargets[a_targetIndex].texture);
    }

    if (g_shadowState.renderTargets[a_slot] != a_targetIndex ||
        g_shadowState.setRenderTargetMode[a_slot] != a_mode ||
        a_mode != 3) {
        g_shadowState.renderTargets[a_slot] = a_targetIndex;
        g_shadowState.cubeMapRenderTarget = -1;
        g_shadowState.setRenderTargetMode[a_slot] = a_mode;
        g_shadowState.stateUpdateFlags |= 1;
    }

    if (a_updateViewport) {
        g_rendererData.UpdateViewPort(0, 0, false);
    }
}
