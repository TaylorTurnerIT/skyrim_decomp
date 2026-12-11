// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100fee0 BSGraphics::Renderer::Renderer_SetShader
// Adapted bodies: none
#include "Renderer_100fee0.h"

namespace BSGraphics
{
    // Mark vertex description dirty, record the active vertex shader in shadow state, and bind it to the device context.
    void Renderer::Renderer_SetShader(VertexShader* a_shader)
    {
        g_shadowState.stateUpdateFlags |= DIRTY_VERTEX_DESC;
        g_shadowState.currentVertexShader = a_shader;
        g_rendererContext->VSSetShader(a_shader->shader, nullptr, 0);
    }
}
