// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x1010290 BSGraphics::Renderer::Renderer_SetPixelShader
// Adapted bodies: none
#include "Renderer_1010290.h"

namespace BSGraphics
{
    // Record the active pixel shader in shadow state and bind its D3D11 shader to the device context.
    void Renderer::Renderer_SetPixelShader(PixelShader* a_shader)
    {
        g_shadowState.currentPixelShader = a_shader;
        g_rendererContext->PSSetShader(a_shader ? a_shader->shader : nullptr, nullptr, 0);
    }
}
