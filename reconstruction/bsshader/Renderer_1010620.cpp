// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x1010620 Renderer::SetScissorRect
// Adapted bodies: none
#include "Renderer_1010620.h"

// Configure a single D3D11 scissor rectangle from position and extent.
void Renderer::SetScissorRect(std::int32_t a_x, std::int32_t a_y, std::int32_t a_width, std::int32_t a_height)
{
    D3D11_RECT rect;
    rect.top = a_y;
    rect.bottom = a_y + a_height;
    rect.left = a_x;
    rect.right = a_x + a_width;
    g_rendererContext->RSSetScissorRects(1, &rect);
}
