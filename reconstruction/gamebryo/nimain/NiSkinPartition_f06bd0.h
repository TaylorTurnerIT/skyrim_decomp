// Source exposure: mixed (community headers, symbol tables, and pinned-image analysis).
// Code origin: declarations and layout from community headers, the CrashLogger layout and pinned-image analysis.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiSkinPartition, NiSkinPartition::Partition, NiStream, BSStreamHeader, NiBinaryStream: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiSkinPartition::LoadBinary, ::SaveBinary, ::IsEqual, ::numPartitions, ::partitions, ::vertexCount, ::unk24: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Partition::vertexDesc, ::bones, ::weights, ::vertexMap, ::bonePalette, ::triList, ::stripLengths, ::vertices, ::triangles, ::numBones, ::strips, ::bonesPerVertex, ::unk44, ::buffData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// IRendererResourceManager, BSGraphics::TriShape: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// ScrapHeap, ScrapHeap::Allocate, ScrapHeap::Deallocate: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiSkinPartition::SetPartitions, ::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// NiSkinPartition::Partition::~Partition: CRASHLOGGER_PDB(59818@2026.10.24) GUESS(low)
// NiSkinPartition::DrawPartition, NiSkinPartition_DrawContext, Partition::SetBuffData, Partition::RemapTriList, Partition::LoadBinary, Partition::SaveBinary, Partition::FreeArrays, Partition::IsEqual, Partition::GetStripIndexCount: CRASHLOGGER_PDB(59818@2026.10.24)
// IRendererResourceManager::Slot00, Slot01, Slot02, Slot08 through Slot1D, CreateVertexBuffer, ReleaseVertexBuffer, DrawGeometry::Slot01 through Slot0B: GUESS(low)
// unk08, unk10, unk20, unk42, unk43, Interaction, VertexInteractions, NormalizeWeights, bone, weight, items, capacity, count, IndexSet, Realloc, CollectMatchingIndices, data, g_rendererResourceManager, g_skinPartitionDrawTable, CreateTriShape, AddRefTriShape, ReleaseTriShape, DrawTriShapeDynamic, DrawTriShape, NiAlloc, NiFree, GetThreadScrapHeap, ReadBytes, WriteBytes, ReadStreamArray, ReadStreamValue, DrawContextHandler, DrawGeometry, PrepareSkinData, GetDynamicData, worldTransform, skinInstance, handler, geometry, passIndex, techniqueIndex, drawFlags: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiStream_f06bd0.h"
#include "gamebryo/nimain/NiObject.h"

class ScrapHeap
{
public:
    void* Allocate(std::size_t a_size, std::size_t a_alignment);
    void Deallocate(void* a_mem);
};

// Free-function stand-in for the community MemoryManager::GetThreadScrapHeap member, which bscore/MemoryManager.h does not declare.
ScrapHeap* GetThreadScrapHeap(MemoryManager* a_mgr, std::uint32_t a_unk = 0);

namespace BSGraphics
{
    struct TriShape
    {
        void*         vertexBuffer;   // 00
        void*         indexBuffer;    // 08
        std::uint64_t vertexDesc;     // 10
        std::uint32_t refCount;       // 18
        std::uint32_t unk1C;          // 1C
        std::uint8_t* rawVertexData;  // 20
        std::uint16_t* rawIndexData;  // 28
    };
    static_assert(sizeof(TriShape) == 0x30, "TriShape size");
}

class IRendererResourceManager
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual BSGraphics::TriShape* CreateTriShape(
        void*         a_vb,
        std::uint64_t a_vertexDesc,
        std::uint16_t* a_indices,
        std::uint32_t a_numIndices);
    virtual void AddRefTriShape(BSGraphics::TriShape* a_triShape);
    virtual void ReleaseTriShape(BSGraphics::TriShape* a_triShape);
    virtual void DrawTriShapeDynamic(
        BSGraphics::TriShape* a_triShape,
        const void*           a_boneTransforms,
        void*                 a_reserved,
        std::uint32_t         a_numTriangles,
        std::uint32_t         a_drawFlags);
    virtual void DrawTriShape(
        BSGraphics::TriShape* a_triShape,
        void*                 a_reserved,
        std::uint32_t         a_numTriangles);
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void* CreateVertexBuffer(std::uint32_t a_size, const void* a_data, std::uint64_t a_vertexDesc);
    virtual void ReleaseVertexBuffer(void* a_vb);
};

extern IRendererResourceManager* g_rendererResourceManager;
extern std::uint8_t g_skinPartitionDrawTable[4][4][3];

// Partial view: only the start of the bone transform array is known.
struct DrawDynamicData
{
    std::uint8_t unk00[0x178];       // 00
    std::uint8_t boneTransforms[1];  // 178
};

struct DrawGeometry
{
    virtual ~DrawGeometry();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual DrawDynamicData* GetDynamicData();

    std::uint8_t unk08[0x74];             // 08
    std::uint8_t worldTransform[0xB4];    // 7C
    void*        skinInstance;            // 130
};
static_assert(offsetof(DrawGeometry, worldTransform) == 0x7C, "DrawGeometry worldTransform offset");
static_assert(offsetof(DrawGeometry, skinInstance) == 0x130, "DrawGeometry skinInstance offset");

struct DrawContextHandler
{
    virtual ~DrawContextHandler();
    virtual void PrepareSkinData(
        void*       a_skinInstance,
        const void* a_partition,
        const void* a_worldTransform);
};

struct NiSkinPartition_DrawContext
{
    DrawContextHandler* handler;         // 00
    DrawGeometry*       geometry;        // 08
    std::uint64_t       unk10;           // 10
    std::uint32_t       passIndex;       // 18
    std::uint32_t       techniqueIndex;  // 1C
    std::uint32_t       unk20;           // 20
    std::uint32_t       drawFlags;       // 24
};
static_assert(offsetof(NiSkinPartition_DrawContext, passIndex) == 0x18, "NiSkinPartition_DrawContext passIndex offset");
static_assert(offsetof(NiSkinPartition_DrawContext, drawFlags) == 0x24, "NiSkinPartition_DrawContext drawFlags offset");

void* NiAlloc(std::size_t a_size);
void NiFree(void* a_ptr);

// RULE-EXCEPTION: R1, NiSkinPartition_f090f0.h declares a partial view of this class for the destructor unit; each unit is compiled alone.
class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        Partition();
        ~Partition();

        static void* operator new[](std::size_t a_size)
        {
            return MemoryManager::Instance().Allocate(a_size, 0, false);
        }

        void LoadBinary(NiStream& a_stream, void* a_vb);
        void SaveBinary(NiStream& a_stream);
        void SetBuffData(BSGraphics::TriShape* a_buffData);
        void RemapTriList();
        void FreeArrays(bool a_keepVertexData);
        std::uint32_t GetStripIndexCount() const;

        bool IsEqual(const Partition& a_other) const;

        std::uint64_t          vertexDesc;      // 00
        std::uint16_t*         bones;           // 08
        float*                 weights;         // 10
        std::uint16_t*         vertexMap;       // 18
        std::uint8_t*          bonePalette;     // 20
        std::uint16_t*         triList;         // 28
        std::uint16_t*         stripLengths;    // 30
        std::uint16_t          vertices;        // 38
        std::uint16_t          triangles;       // 3A
        std::uint16_t          numBones;        // 3C
        std::uint16_t          strips;          // 3E
        std::uint16_t          bonesPerVertex;  // 40
        std::uint8_t           unk42;           // 42
        std::uint8_t           unk43;           // 43
        float                  unk44;           // 44
        BSGraphics::TriShape*  buffData;        // 48
    };
    static_assert(sizeof(Partition) == 0x50, "Partition size");

    struct Interaction
    {
        std::uint32_t bone;    // 00
        float         weight;  // 04
    };
    static_assert(sizeof(Interaction) == 0x8, "Interaction size");

    struct VertexInteractions
    {
        void NormalizeWeights();

        Interaction*  items;     // 00
        std::uint32_t capacity;  // 08
        std::uint32_t count;     // 0C
    };
    static_assert(sizeof(VertexInteractions) == 0x10, "VertexInteractions size");

    struct IndexSet
    {
        void Realloc(std::uint32_t a_newCapacity)
        {
            if (a_newCapacity == capacity) {
                return;
            }
            std::uint16_t* newData;
            if (a_newCapacity > 0) {
                newData = static_cast<std::uint16_t*>(
                    NiAlloc(static_cast<std::size_t>(a_newCapacity) * sizeof(std::uint16_t)));
                for (std::uint32_t j = 0; j < count; ++j) {
                    newData[j] = data[j];
                }
            } else {
                newData = nullptr;
            }
            NiFree(data);
            data = newData;
            capacity = a_newCapacity;
        }

        void CollectMatchingIndices(
            std::uint32_t        a_target,
            const std::uint32_t* a_values,
            std::uint32_t        a_count);

        std::uint16_t* data;      // 00
        std::uint32_t  capacity;  // 08
        std::uint32_t  count;     // 0C
    };
    static_assert(sizeof(IndexSet) == 0x10, "IndexSet size");

    ~NiSkinPartition() override;  // 00
    const NiRTTI* GetRTTI() const override;  // 02
    void LoadBinary(NiStream& a_stream) override;  // 18
    void LinkObject(NiStream& a_stream) override;  // 19
    bool RegisterStreamables(NiStream& a_stream) override;  // 1A
    void SaveBinary(NiStream& a_stream) override;  // 1B
    bool IsEqual(NiObject* a_object) override;  // 1C

    void SetPartitions(Partition* a_partitions, std::uint32_t a_numPartitions);
    virtual bool DrawPartition(NiSkinPartition_DrawContext* a_context, std::uint32_t a_partitionIndex);  // 25

    std::uint32_t numPartitions;  // 10
    std::uint32_t unk14;          // 14
    Partition*    partitions;     // 18
    std::uint32_t vertexCount;    // 20
    std::uint32_t unk24;          // 24
};
static_assert(sizeof(NiSkinPartition) == 0x28, "NiSkinPartition size");
