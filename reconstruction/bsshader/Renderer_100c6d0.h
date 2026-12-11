// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// BSGraphics, Renderer, MapDynamicShapeBuffer, MapDynamicBuffer: CRASHLOGGER_PDB(59818@2026.10.24)
// DynamicShapeBuffer, unknown00, dataOffset, dataSize: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

namespace BSGraphics
{
    struct DynamicShapeBuffer
    {
        std::uint8_t  unknown00[0x18];  // 00
        std::uint32_t dataOffset;       // 18
        std::uint32_t dataSize;         // 1C
    };
    static_assert(offsetof(DynamicShapeBuffer, dataOffset) == 0x18, "dataOffset offset");
    static_assert(offsetof(DynamicShapeBuffer, dataSize) == 0x1C, "dataSize offset");

    class Renderer
    {
    public:
        void* MapDynamicBuffer(std::uint32_t a_size, std::uint32_t* a_offset);
        void* MapDynamicShapeBuffer(void* a_unk1, DynamicShapeBuffer* a_buffer, void* a_unk3, std::uint32_t a_size);
    };
}
