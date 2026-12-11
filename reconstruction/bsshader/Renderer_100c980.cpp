// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// 0x100c980 BSGraphics::Renderer::DrawParticleShaderDynamicTriShape
// Adapted bodies: none
#include "Renderer_100c980.h"

namespace BSGraphics
{
    // Upload particle vertices into the dynamic buffer, ensure the particle input layout is created and cached, and draw indexed quads.
    void Renderer::DrawParticleShaderDynamicTriShape(const void* a_vertexData, std::uint32_t a_vertexCount)
    {
        std::uint32_t stride = 0x30;
        std::uint32_t dynamicOffset = 0;
        std::uint32_t byteSize = a_vertexCount * 0x30;

        void* mapped = MapDynamicBuffer(byteSize, &dynamicOffset);
        CopyBytes(mapped, byteSize, a_vertexData, byteSize);
        g_rendererContext->Unmap(reinterpret_cast<ID3D11Resource*>(g_dynamicBuffers[g_currentDynamicBufferIndex]), 0);

        if (g_shadowState.topology != kTopologyTriangleList) {
            g_shadowState.topology = kTopologyTriangleList;
            g_shadowState.stateUpdateFlags |= kDirtyPrimitiveTopology;
        }
        g_shadowState.stateUpdateFlags &= ~kDirtyVertexDesc;
        UpdateRendererState(false);

        if (!g_particleInputLayout) {
            D3D11_INPUT_ELEMENT_DESC elements[4];
            elements[0].semanticName = "POSITION";
            elements[0].semanticIndex = 0;
            elements[0].format = DXGI_FORMAT_R32G32B32A32_FLOAT;
            elements[0].inputSlot = 0;
            elements[0].alignedByteOffset = 0;
            elements[0].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[0].instanceDataStepRate = 0;

            elements[1].semanticName = "NORMAL";
            elements[1].semanticIndex = 0;
            elements[1].format = DXGI_FORMAT_R32G32B32A32_FLOAT;
            elements[1].inputSlot = 0;
            elements[1].alignedByteOffset = 0x10;
            elements[1].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[1].instanceDataStepRate = 0;

            elements[2].semanticName = "TEXCOORD";
            elements[2].semanticIndex = 0;
            elements[2].format = DXGI_FORMAT_R32G32B32_FLOAT;
            elements[2].inputSlot = 0;
            elements[2].alignedByteOffset = 0x20;
            elements[2].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[2].instanceDataStepRate = 0;

            elements[3].semanticName = "TEXCOORD";
            elements[3].semanticIndex = 1;
            elements[3].format = DXGI_FORMAT_R8G8B8A8_SINT;
            elements[3].inputSlot = 0;
            elements[3].alignedByteOffset = 0x2C;
            elements[3].inputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elements[3].instanceDataStepRate = 0;

            VertexShader* vs = g_shadowState.currentVertexShader;
            g_device->CreateInputLayout(elements, 4, &vs->shaderBytecode, vs->bytecodeLength, &g_particleInputLayout);
        }

        std::uint64_t layoutKey = g_shadowState.currentVertexShader->vertexDesc & g_shadowState.vertexDesc;
        if (!g_inputLayoutMap.Find(layoutKey)) {
            g_inputLayoutMap.SetAt(layoutKey, g_particleInputLayout);
        }

        g_rendererContext->IASetInputLayout(g_particleInputLayout);
        g_shadowState.stateUpdateFlags |= kDirtyVertexDesc;

        g_rendererContext->IASetIndexBuffer(g_particleIndexBuffer, DXGI_FORMAT_R16_UINT, 0);
        g_rendererContext->IASetVertexBuffers(0, 1, &g_dynamicBuffers[g_currentDynamicBufferIndex], &stride, &dynamicOffset);
        g_rendererContext->DrawIndexed((a_vertexCount >> 2) * 6, 0, 0);
    }
}
