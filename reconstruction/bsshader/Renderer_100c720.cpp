// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100c720 BSGraphics::Renderer::DrawIndexedTriangleListDynamicStreamFromShape
// Adapted bodies: none
#include "Renderer_100c720.h"

namespace BSGraphics
{
    // Draw an indexed triangle list using the shape's static vertex buffer and the dynamic stream at its stored offset.
    void Renderer::DrawIndexedTriangleListDynamicStreamFromShape(DynamicTriShape* a_shape, void* a_unused,
                                                                 std::uint32_t a_startIndex, std::uint32_t a_triangleCount)
    {
        (void)a_unused;
        ID3D11Buffer* vertexBuffer = a_shape->vertexBuffer;
        ID3D11Buffer* indexBuffer = a_shape->indexBuffer;
        std::uint64_t vertexDesc = a_shape->vertexDesc;
        std::uint32_t dynamicOffset = a_shape->dataOffset;

        if (g_shadowState.vertexDesc != vertexDesc) {
            g_shadowState.vertexDesc = vertexDesc;
            g_shadowState.stateUpdateFlags |= kDirtyVertexDesc;
        }
        if (g_shadowState.topology != kTopologyTriangleList) {
            g_shadowState.topology = kTopologyTriangleList;
            g_shadowState.stateUpdateFlags |= kDirtyPrimitiveTopology;
        }
        UpdateRendererState(false);

        g_rendererContext->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R16_UINT, 0);

        std::uint32_t strides[2] = {
            static_cast<std::uint32_t>((vertexDesc << 2) & 0x3C),
            static_cast<std::uint32_t>((vertexDesc >> 2) & 0x3C)
        };
        std::uint32_t offsets[2] = { 0, dynamicOffset };
        ID3D11Buffer* buffers[2] = {
            vertexBuffer,
            g_dynamicBuffers[g_currentDynamicBufferIndex]
        };

        g_rendererContext->IASetVertexBuffers(0, 2, buffers, strides, offsets);
        g_rendererContext->DrawIndexed(a_triangleCount * 3, a_startIndex, 0);
    }
}
