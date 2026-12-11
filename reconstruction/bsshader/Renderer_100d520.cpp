// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100d520 BSGraphics::Renderer::DrawLinesDynamicStream
// Adapted bodies: none
#include "Renderer_100d520.h"

namespace BSGraphics
{
    // Update shadow state for line-list rendering, bind static and dynamic vertex streams with the shape's index buffer, and draw indexed lines.
    void Renderer::DrawLinesDynamicStream(LineShape* a_shape, std::uint32_t a_dynamicOffset,
                                          std::uint32_t a_startIndex, std::uint32_t a_lineCount)
    {
        if (g_shadowState.vertexDesc != a_shape->vertexDesc) {
            g_shadowState.vertexDesc = a_shape->vertexDesc;
            g_shadowState.stateUpdateFlags |= kDirtyVertexDesc;
        }
        if (g_shadowState.topology != kTopologyLineList) {
            g_shadowState.topology = kTopologyLineList;
            g_shadowState.stateUpdateFlags |= kDirtyPrimitiveTopology;
        }
        UpdateRendererState(false);

        g_rendererContext->IASetIndexBuffer(a_shape->indexBuffer, DXGI_FORMAT_R16_UINT, 0);

        std::uint64_t vertexDesc = a_shape->vertexDesc;
        std::uint32_t offsets[2];
        offsets[0] = 0;
        offsets[1] = a_dynamicOffset;

        std::uint32_t strides[2];
        strides[0] = static_cast<std::uint32_t>((vertexDesc << 2) & 0x3C);
        strides[1] = static_cast<std::uint32_t>((vertexDesc >> 2) & 0x3C);

        ID3D11Buffer* buffers[2];
        buffers[0] = a_shape->vertexBuffer;
        buffers[1] = g_dynamicBuffers[g_currentDynamicBufferIndex];

        g_rendererContext->IASetVertexBuffers(0, 2, buffers, strides, offsets);
        g_rendererContext->DrawIndexed(a_lineCount * 2, a_startIndex, 0);
    }
}
