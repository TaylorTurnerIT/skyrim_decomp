// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiSkinPartition, NiSkinPartition::Partition, NiSkinPartition::SaveBinary, NiObject, NiStream, BSGraphics, TriShape, numPartitions, partitions, vertexCount, unk24, vertexDesc, buffData, vertexBuffer, indexBuffer, refCount, rawVertexData, rawIndexData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Partition::SaveBinary: CRASHLOGGER_PDB(59818@2026.10.24)
// TriShapeRawData, AcquireRawData, unk14, unk1C, unknown08: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiObject.h"
#include "gamebryo/nimain/NiStream_f06bd0.h"

struct TriShapeRawData
{
    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    std::uint8_t*  rawVertexData;  // 00
    std::uint16_t* rawIndexData;   // 08
};
static_assert(sizeof(TriShapeRawData) == 0x10, "TriShapeRawData size");

namespace BSGraphics
{
    struct TriShape
    {
        // Allocate a snapshot view of the tri-shape's raw vertex and index pointers for shared callers.
        TriShapeRawData* AcquireRawData() const
        {
            auto* const rawData = new TriShapeRawData;
            rawData->rawVertexData = rawVertexData;
            rawData->rawIndexData = rawIndexData;
            return rawData;
        }

        void*          vertexBuffer;   // 00
        void*          indexBuffer;    // 08
        std::uint64_t  vertexDesc;     // 10
        std::uint32_t  refCount;       // 18
        std::uint32_t  unk1C;          // 1C
        std::uint8_t*  rawVertexData;  // 20
        std::uint16_t* rawIndexData;   // 28
    };
    static_assert(sizeof(TriShape) == 0x30, "TriShape size");
}

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        void SaveBinary(NiStream& a_stream);

        std::uint64_t         vertexDesc;       // 00
        std::uint8_t          unknown08[0x40];  // 08
        BSGraphics::TriShape* buffData;         // 48
    };
    static_assert(sizeof(Partition) == 0x50, "Partition size");

    ~NiSkinPartition() override;
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xf07040

    std::uint32_t numPartitions;  // 10
    std::uint32_t unk14;          // 14
    Partition*    partitions;     // 18
    std::uint32_t vertexCount;    // 20
    std::uint32_t unk24;          // 24
};
static_assert(sizeof(NiSkinPartition) == 0x28, "NiSkinPartition size");
