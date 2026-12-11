// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100d3f0 BSGraphics::Renderer::DrawDynamicLines
// Adapted bodies: none
#include "Renderer_100d3f0.h"

namespace BSGraphics
{
    // Update shadow state for line-list rendering, bind static and dynamic vertex streams from the shape, draw indexed lines, and reset the dynamic offset.
    void Renderer::DrawDynamicLines(DynamicLineShape* a_shape, std::uint32_t a_startIndex, std::uint32_t a_lineCount)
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
        std::uint32_t strides[2] = {
            static_cast<std::uint32_t>((vertexDesc << 2) & 0x3C),
            static_cast<std::uint32_t>((vertexDesc >> 2) & 0x3C)
        };
        std::uint32_t offsets[2] = { 0, a_shape->dataOffset };
        ID3D11Buffer* buffers[2] = {
            a_shape->vertexBuffer,
            g_dynamicBuffers[g_currentDynamicBufferIndex]
        };

        g_rendererContext->IASetVertexBuffers(0, 2, buffers, strides, offsets);
        g_rendererContext->DrawIndexed(a_lineCount * 2, a_startIndex, 0);

        a_shape->dataOffset = 0xFFFFFFFF;
    }
}
