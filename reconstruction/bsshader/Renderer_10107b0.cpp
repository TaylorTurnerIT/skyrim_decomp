// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x10107b0 BSGraphics::Renderer::SetPerFrameBuffers
// Adapted bodies: none
#include "Renderer_10107b0.h"

namespace BSGraphics
{
    // Reset shadow state, clear read-only depth mode, and bind the per-frame constant buffers to the shader stages.
    void Renderer::SetPerFrameBuffers()
    {
        g_shadowState.ResetState();
        data.readOnlyDepth = false;
        g_rendererContext->PSSetConstantBuffers(11, 1, &g_perFramePSBuffer);
        g_rendererContext->VSSetConstantBuffers(12, 1, &g_perFrameBuffer);
        g_rendererContext->PSSetConstantBuffers(12, 1, &g_perFrameBuffer);
    }
}
