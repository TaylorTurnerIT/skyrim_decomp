// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100cc20 BSGraphics::Renderer::DrawStripParticles
// Adapted bodies: none
#include "Renderer_100cc20.h"

namespace BSGraphics
{
    // Upload strip particle vertices and indices into dynamic buffers, ensure the strip-particle input layout is created and cached, and draw indexed triangle strips.
    void Renderer::DrawStripParticles(const void* a_vertexData, std::uint32_t a_vertexCount,
                                      const void* a_indexData, std::uint32_t a_indexCount)
    {
        std::uint32_t stride = 0x28;
        std::uint32_t dynamicOffset = 0;
        std::uint32_t vertexByteSize = a_vertexCount * 0x28;

        void* mappedVertices = MapDynamicBuffer(vertexByteSize, &dynamicOffset);
        CopyBytes(mappedVertices, vertexByteSize, a_vertexData, vertexByteSize);
        g_rendererContext->Unmap(reinterpret_cast<ID3D11Resource*>(g_dynamicBuffers[g_currentDynamicBufferIndex]), 0);
        g_rendererContext->IASetVertexBuffers(0, 1, &g_dynamicBuffers[g_currentDynamicBufferIndex], &stride, &dynamicOffset);

        void* mappedIndices = MapDynamicBuffer(a_indexCount * 2, &dynamicOffset);
        std::size_t indexByteSize = a_indexCount * sizeof(std::uint16_t);
        CopyBytes(mappedIndices, indexByteSize, a_indexData, indexByteSize);
        g_rendererContext->Unmap(reinterpret_cast<ID3D11Resource*>(g_dynamicBuffers[g_currentDynamicBufferIndex]), 0);
        g_rendererContext->IASetIndexBuffer(g_dynamicBuffers[g_currentDynamicBufferIndex], DXGI_FORMAT_R16_UINT, dynamicOffset);

        if (g_shadowState.topology != kTopologyTriangleStrip) {
            g_shadowState.topology = kTopologyTriangleStrip;
            g_shadowState.stateUpdateFlags |= kDirtyPrimitiveTopology;
        }
        g_shadowState.stateUpdateFlags &= ~kDirtyVertexDesc;
        UpdateRendererState(false);

        if (!g_stripParticleInputLayout) {
            D3D11_INPUT_ELEMENT_DESC elements[4];
            elements[0].semanticName = "POSITION";
            elements[0].semanticIndex = 0;
            elements[0].format = DXGI_FORMAT_R32G32B32_FLOAT;
            elements[0].inputSlot = 0;
            elements[0].alignedByteOffset = 0;
            elements[0].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[0].instanceDataStepRate = 0;

            elements[1].semanticName = "TEXCOORD";
            elements[1].semanticIndex = 0;
            elements[1].format = DXGI_FORMAT_R32G32B32_FLOAT;
            elements[1].inputSlot = 0;
            elements[1].alignedByteOffset = 0x0C;
            elements[1].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[1].instanceDataStepRate = 0;

            elements[2].semanticName = "NORMAL";
            elements[2].semanticIndex = 0;
            elements[2].format = DXGI_FORMAT_R32G32B32_FLOAT;
            elements[2].inputSlot = 0;
            elements[2].alignedByteOffset = 0x18;
            elements[2].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[2].instanceDataStepRate = 0;

            elements[3].semanticName = "COLOR";
            elements[3].semanticIndex = 0;
            elements[3].format = DXGI_FORMAT_R8G8B8A8_UNORM;
            elements[3].inputSlot = 0;
            elements[3].alignedByteOffset = 0x24;
            elements[3].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[3].instanceDataStepRate = 0;

            VertexShader* vs = g_shadowState.currentVertexShader;
            g_device->CreateInputLayout(elements, 4, &vs->shaderBytecode, vs->bytecodeLength, &g_stripParticleInputLayout);
        }

        g_rendererContext->IASetInputLayout(g_stripParticleInputLayout);

        std::uint64_t layoutKey = g_shadowState.currentVertexShader->vertexDesc & g_shadowState.vertexDesc;
        if (!g_inputLayoutMap.Find(layoutKey)) {
            g_inputLayoutMap.SetAt(layoutKey, g_stripParticleInputLayout);
        }

        g_shadowState.stateUpdateFlags |= kDirtyVertexDesc;
        g_rendererContext->DrawIndexed(a_indexCount, 0, 0);
    }
}
