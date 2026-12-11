// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0x100c6d0 BSGraphics::Renderer::MapDynamicShapeBuffer
// Adapted bodies: none
#include "Renderer_100c6d0.h"

namespace BSGraphics
{
    // Map a dynamic vertex buffer for the shape, defaulting to the buffer's stored size when a_size is zero.
    void* Renderer::MapDynamicShapeBuffer(void* a_unk1, DynamicShapeBuffer* a_buffer, void* a_unk3, std::uint32_t a_size)
    {
        (void)a_unk1;
        (void)a_unk3;
        if (a_size == 0) {
            a_size = a_buffer->dataSize;
        }
        return MapDynamicBuffer(a_size, &a_buffer->dataOffset);
    }
}
