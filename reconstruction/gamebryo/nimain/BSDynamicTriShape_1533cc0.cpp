// Source exposure: mixed (community declarations; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// 0x1533cc0 BSDynamicTriShape::UpdateGeometry
// Adapted bodies: none
#include "BSDynamicTriShape_1533cc0.h"

#include <algorithm>

// Rebuild dynamic quad vertex data from the attached particle property.
void BSDynamicTriShape::UpdateGeometry()
{
    ParticleGeometryProperty* prop = properties[1];
    constexpr std::uint32_t kMaxQuads = 0x3FFF;
    constexpr std::size_t kVertexBytes = 48;
    std::uint32_t count = std::min(kMaxQuads, prop->GetActiveCount());

    vertexCount = static_cast<std::uint16_t>(count << 2);
    if (count == 0) {
        return;
    }

    std::uint32_t quadCapacity = static_cast<std::uint32_t>(dataSize / kVertexBytes) / 4u;
    if (count > quadCapacity) {
        std::uint32_t factor = std::max(1u, prop->chunkFactor);
        std::uint32_t targetQuads = std::min(kMaxQuads, factor * 78u);
        ResizeDynamicData(targetQuads * 192u);
    }

    void* data = LockDynamicData();
    prop->FillVertices(data, count);
    UnlockDynamicData();
}
