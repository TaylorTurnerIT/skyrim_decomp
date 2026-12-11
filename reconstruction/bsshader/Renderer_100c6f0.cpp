// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x100c6f0 BSGraphics::Renderer::UnmapDynamicBuffer
// Adapted bodies: none
#include "Renderer_100c6f0.h"

namespace BSGraphics
{
    // Unmap the currently active dynamic vertex buffer from the D3D11 device context.
    void Renderer::UnmapDynamicBuffer()
    {
        g_rendererContext->Unmap(g_dynamicBuffers[g_currentDynamicBufferIndex], 0);
    }
}
