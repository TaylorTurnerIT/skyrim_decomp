// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSDynamicTriShape, properties, vertexCount, dataSize: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// ParticleGeometryProperty, GetActiveCount, FillVertices, UpdateGeometry, ResizeDynamicData, LockDynamicData, UnlockDynamicData, chunkFactor, unknown00, unknown130, unknown15C, unknown174: GUESS(low) STANDIN
#pragma once

#include <cstdint>

class ParticleGeometryProperty
{
public:
    std::uint32_t GetActiveCount();
    void          FillVertices(void* a_buffer, std::uint32_t a_quadCount);

    std::uint8_t  unknown00[0x160];  // 000
    std::uint32_t chunkFactor;       // 160
};

class BSDynamicTriShape
{
public:
    void  ResizeDynamicData(std::uint32_t a_size);
    void* LockDynamicData();
    void  UnlockDynamicData();
    void  UpdateGeometry();  // compared: 0x1533cc0

    std::uint8_t              unknown00[0x120];   // 000
    ParticleGeometryProperty* properties[2];      // 120
    std::uint8_t              unknown130[0x2A];   // 130
    std::uint16_t             vertexCount;        // 15A
    std::uint8_t              unknown15C[0x14];   // 15C
    std::uint32_t             dataSize;           // 170
    std::uint8_t              unknown174[0xC];    // 174
};
static_assert(sizeof(BSDynamicTriShape) == 0x180, "BSDynamicTriShape size");
