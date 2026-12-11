// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100bed0 BSGraphics::Renderer::DrawIndexedInstancedTriangles
// Adapted bodies: none
#include "Renderer_100bed0.h"

namespace BSGraphics
{
    // Update shadow state, bind the geometry and instance vertex streams with the shape's index buffer, and draw instanced triangles.
    void Renderer::DrawIndexedInstancedTriangles(TriShape* a_shape, std::uint32_t a_startIndex,
                                                 std::uint32_t a_triangleCount, std::uint32_t a_instanceCount,
                                                 std::uint64_t a_vertexDesc, InstanceBuffer* a_instanceBuffer)
    {
        if (g_shadowState.vertexDesc != a_vertexDesc) {
            g_shadowState.vertexDesc = a_vertexDesc;
            g_shadowState.stateUpdateFlags |= kDirtyVertexDesc;
        }
        if (g_shadowState.topology != kTopologyTriangleList) {
            g_shadowState.topology = kTopologyTriangleList;
            g_shadowState.stateUpdateFlags |= kDirtyPrimitiveTopology;
        }
        UpdateRendererState(false);

        g_rendererContext->IASetIndexBuffer(a_shape->indexBuffer, DXGI_FORMAT_R16_UINT, 0);

        std::uint32_t strides[2];
        strides[0] = static_cast<std::uint32_t>((a_vertexDesc << 2) & 0x3C);
        strides[1] = static_cast<std::uint32_t>((a_vertexDesc >> 2) & 0x3C);

        std::uint32_t offsets[2] = { 0, 0 };

        ID3D11Buffer* buffers[2];
        buffers[0] = a_shape->vertexBuffer;
        buffers[1] = a_instanceBuffer->buffer;

        g_rendererContext->IASetVertexBuffers(0, 2, buffers, strides, offsets);
        g_rendererContext->DrawIndexedInstanced(a_triangleCount * 3, a_instanceCount, a_startIndex, 0, 0);
    }
}
