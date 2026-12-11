// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// BSGraphics, Renderer, DrawIndexedTriangleListDynamicStreamFromShape: CRASHLOGGER_PDB(59818@2026.10.24)
// VertexShader, RendererShadowState, stateUpdateFlags, vertexDesc, currentVertexShader, topology: STANDIN COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// DynamicTriShape, vertexBuffer, indexBuffer, dataOffset, UpdateRendererState, g_rendererContext, g_shadowState, g_dynamicBuffers, g_currentDynamicBufferIndex, unknown04, unknown350: GUESS(low)
// ID3D11DeviceContext, ID3D11Resource, ID3D11Buffer, ID3D11InputLayout, DXGI_FORMAT: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

struct ID3D11Resource;
struct ID3D11Buffer;
struct ID3D11InputLayout;

enum DXGI_FORMAT : std::uint32_t
{
    DXGI_FORMAT_R16_UINT = 57
};

// Minimal opaque D3D11 device-context prefix exposing observed virtual slots up to slot 20.
struct ID3D11DeviceContext
{
    virtual void UnknownSlot0() = 0;
    virtual void UnknownSlot1() = 0;
    virtual void UnknownSlot2() = 0;
    virtual void UnknownSlot3() = 0;
    virtual void UnknownSlot4() = 0;
    virtual void UnknownSlot5() = 0;
    virtual void UnknownSlot6() = 0;
    virtual void UnknownSlot7() = 0;
    virtual void UnknownSlot8() = 0;
    virtual void UnknownSlot9() = 0;
    virtual void UnknownSlot10() = 0;
    virtual void UnknownSlot11() = 0;
    virtual void DrawIndexed(std::uint32_t a_indexCount, std::uint32_t a_startIndexLocation,
                             std::int32_t a_baseVertexLocation) = 0;  // 12
    virtual void UnknownSlot13() = 0;
    virtual void UnknownSlot14() = 0;
    virtual void Unmap(ID3D11Resource* a_resource, std::uint32_t a_subresource) = 0;  // 15
    virtual void UnknownSlot16() = 0;
    virtual void IASetInputLayout(ID3D11InputLayout* a_inputLayout) = 0;  // 17
    virtual void IASetVertexBuffers(std::uint32_t a_startSlot, std::uint32_t a_numBuffers,
                                    ID3D11Buffer* const* a_vertexBuffers, const std::uint32_t* a_strides,
                                    const std::uint32_t* a_offsets) = 0;  // 18
    virtual void IASetIndexBuffer(ID3D11Buffer* a_indexBuffer, DXGI_FORMAT a_format,
                                  std::uint32_t a_offset) = 0;  // 19
    virtual void DrawIndexedInstanced(std::uint32_t a_indexCountPerInstance, std::uint32_t a_instanceCount,
                                      std::uint32_t a_startIndexLocation, std::int32_t a_baseVertexLocation,
                                      std::uint32_t a_startInstanceLocation) = 0;  // 20
};

void UpdateRendererState(bool a_isCompute);

namespace BSGraphics
{
    constexpr std::uint32_t kDirtyVertexDesc = 0x400;
    constexpr std::uint32_t kDirtyPrimitiveTopology = 0x800;
    constexpr std::uint32_t kTopologyTriangleList = 4;

    struct DynamicTriShape
    {
        ID3D11Buffer* vertexBuffer;  // 00
        ID3D11Buffer* indexBuffer;   // 08
        std::uint64_t vertexDesc;    // 10
        std::uint32_t dataOffset;    // 18
    };
    static_assert(offsetof(DynamicTriShape, indexBuffer) == 0x08, "indexBuffer offset");
    static_assert(offsetof(DynamicTriShape, vertexDesc) == 0x10, "vertexDesc offset");
    static_assert(offsetof(DynamicTriShape, dataOffset) == 0x18, "dataOffset offset");

    struct VertexShader;

    struct RendererShadowState
    {
        std::uint32_t stateUpdateFlags;     // 000
        std::uint8_t  unknown04[0x33C];     // 004
        std::uint64_t vertexDesc;           // 340
        VertexShader* currentVertexShader;  // 348
        std::uint8_t  unknown350[0x8];      // 350
        std::uint32_t topology;             // 358
    };
    static_assert(offsetof(RendererShadowState, vertexDesc) == 0x340, "vertexDesc offset");
    static_assert(offsetof(RendererShadowState, currentVertexShader) == 0x348, "currentVertexShader offset");
    static_assert(offsetof(RendererShadowState, topology) == 0x358, "topology offset");

    extern ID3D11DeviceContext* g_rendererContext;
    extern RendererShadowState  g_shadowState;
    extern ID3D11Buffer*        g_dynamicBuffers[3];
    extern std::uint32_t        g_currentDynamicBufferIndex;

    class Renderer
    {
    public:
        void DrawIndexedTriangleListDynamicStreamFromShape(DynamicTriShape* a_shape, void* a_unused,
                                                           std::uint32_t a_startIndex, std::uint32_t a_triangleCount);
    };
}
