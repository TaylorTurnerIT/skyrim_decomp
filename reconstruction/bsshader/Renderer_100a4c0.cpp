// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// 0x100a4c0 BSGraphics::Renderer::ClearRenderTargetViewNone
// Adapted bodies: none
#include "Renderer_100a4c0.h"

namespace BSGraphics
{
    // Clear the currently active render target view using the renderer's stored clear color.
    void Renderer::ClearRenderTargetViewNone()
    {
        g_rendererContext->ClearRenderTargetView(data.renderTargets[g_renderTargetManager.GetCurrentRenderTarget()].RTV, data.clearColor);
    }
}
