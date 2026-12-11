// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100bcd0 BSGraphics::Renderer::DrawIndexedTriangleList
// Adapted bodies: none
#include "Renderer_100bcd0.h"

namespace BSGraphics
{
    // Update shadow state for triangle-list rendering, bind index and vertex buffers, and draw indexed triangles.
    void Renderer::DrawIndexedTriangleList(TriShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_triangleCount)
    {
        if (g_shadowState.vertexDesc != a_shape->vertexDesc) {
            g_shadowState.vertexDesc = a_shape->vertexDesc;
            g_shadowState.stateUpdateFlags |= kDirtyVertexDesc;
        }
        if (g_shadowState.topology != kTopologyTriangleList) {
            g_shadowState.topology = kTopologyTriangleList;
            g_shadowState.stateUpdateFlags |= kDirtyPrimitiveTopology;
        }
        UpdateRendererState(false);

        g_rendererContext->IASetIndexBuffer(a_shape->indexBuffer, DXGI_FORMAT_R16_UINT, 0);

        std::uint32_t stride = static_cast<std::uint32_t>((a_shape->vertexDesc << 2) & 0x3C);
        std::uint32_t offset = 0;
        g_rendererContext->IASetVertexBuffers(0, 1, &a_shape->vertexBuffer, &stride, &offset);

        g_rendererContext->DrawIndexed(a_triangleCount * 3, a_startIndex, 0);
    }
}
