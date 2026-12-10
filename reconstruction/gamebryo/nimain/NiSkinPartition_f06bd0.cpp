// Source exposure: mixed (community headers, symbol tables, and pinned-image analysis).
// Code origin: original reconstruction from pinned-image analysis.
// Adapted bodies: none
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-reconstruction.json
// 0xf06bd0 NiSkinPartition::LoadBinary
// 0xf07200 NiSkinPartition::IsEqual
// 0xf074d0 NiSkinPartition::Partition::~Partition
// 0xf07550 NiSkinPartition::Partition::SetBuffData
// 0xf075a0 NiSkinPartition::Partition::RemapTriList
// 0xf075f0 NiSkinPartition::Partition::LoadBinary
// 0xf080f0 NiSkinPartition::Partition::FreeArrays
// 0xf08380 NiSkinPartition::SetPartitions
// 0xf084c0 NiSkinPartition::DrawPartition
// 0xf08ad0 NiSkinPartition::VertexInteractions::NormalizeWeights
// 0xf08e30 NiSkinPartition::IndexSet::CollectMatchingIndices
// 0xf09050 NiSkinPartition::Partition::~Partition
#include "NiSkinPartition_f06bd0.h"

#include <cstring>

// Reads a count of T elements from the binary stream and advances the stream position.
template <class T>
inline void ReadStreamArray(NiBinaryStream& a_str, T* a_data, std::uint32_t a_count)
{
    std::uint32_t size = sizeof(T);
    a_str.ReadBytes(a_data, a_count * size, &size, 1);
}

// Reads a single T value from the stream's input binary stream.
template <class T>
inline void ReadStreamValue(NiStream& a_stream, T& a_value)
{
    ReadStreamArray(*a_stream.iStr, &a_value, 1);
}

// Loads skin partitions and, for stream version >= 100, shared vertex buffer data.
void NiSkinPartition::LoadBinary(NiStream& a_stream)
{
    NiObject::LoadBinary(a_stream);

    ReadStreamValue(a_stream, numPartitions);
    if (numPartitions == 0) {
        return;
    }

    partitions = new Partition[numPartitions];

    void* vb = nullptr;
    if (a_stream.header.version >= 100) {
        std::uint32_t vertexDataSize;
        std::uint32_t vertexStride;
        std::uint64_t vertexDesc;
        ReadStreamValue(a_stream, vertexDataSize);
        ReadStreamValue(a_stream, vertexStride);
        ReadStreamValue(a_stream, vertexDesc);
        vertexCount = vertexDataSize / vertexStride;

        // The names of the vertex-descriptor flag masks and of the stream version threshold are not recovered.
        std::uint32_t componentSizes[64];
        componentSizes[0] = 2;
        componentSizes[1] = 2;
        componentSizes[2] = 2;
        componentSizes[3] = 2;
        std::uint32_t count = 4;
        if ((vertexDesc & 0x0080200000000000ULL) != 0) {
            componentSizes[4] = 2;
            componentSizes[5] = 2;
            count = 6;
        }
        if ((vertexDesc & 0x0100400000000000ULL) != 0) {
            componentSizes[count++] = 2;
            componentSizes[count++] = 2;
        }
        if ((vertexDesc & 0x0200800000000000ULL) != 0) {
            componentSizes[count] = 1;
            componentSizes[count + 1] = 1;
            componentSizes[count + 2] = 1;
            componentSizes[count + 3] = 1;
            count += 4;
        }
        if ((vertexDesc & 0x0401000000000000ULL) != 0) {
            componentSizes[count] = 1;
            componentSizes[count + 1] = 1;
            componentSizes[count + 2] = 1;
            componentSizes[count + 3] = 1;
            count += 4;
        }
        if ((vertexDesc & 0x0802000000000000ULL) != 0) {
            componentSizes[count++] = 4;
        }
        if ((vertexDesc & 0x1004000000000000ULL) != 0) {
            componentSizes[count] = 2;
            componentSizes[count + 1] = 2;
            componentSizes[count + 2] = 2;
            componentSizes[count + 3] = 2;
            count += 4;
            componentSizes[count++] = 4;
        }
        if ((vertexDesc & 0x4010000000000000ULL) != 0) {
            componentSizes[count++] = 4;
        }

        void* buffer = GetThreadScrapHeap(&MemoryManager::Instance())->Allocate(vertexDataSize, 8);
        a_stream.iStr->ReadBytes(buffer, vertexDataSize, componentSizes, count);
        vb = g_rendererResourceManager->CreateVertexBuffer(vertexDataSize, buffer, vertexDesc);
        GetThreadScrapHeap(&MemoryManager::Instance())->Deallocate(buffer);
    }

    for (std::uint32_t i = 0; i < numPartitions; ++i) {
        partitions[i].LoadBinary(a_stream, vb);
    }

    if (vb) {
        g_rendererResourceManager->ReleaseVertexBuffer(vb);
    }
}

// Inline helper of NiSkinPartition::IsEqual: compares two partition records field by field and buffer by
// buffer. It is compared only as inlined into that function; this unit does not claim an out-of-line copy.
inline bool NiSkinPartition::Partition::IsEqual(const Partition& a_other) const
{
    if (vertices != a_other.vertices) {
        return false;
    }
    if (triangles != a_other.triangles) {
        return false;
    }
    if (numBones != a_other.numBones) {
        return false;
    }
    if (strips != a_other.strips) {
        return false;
    }
    if (bonesPerVertex != a_other.bonesPerVertex) {
        return false;
    }
    if (std::memcmp(bones, a_other.bones, numBones * sizeof(std::uint16_t)) != 0) {
        return false;
    }
    if (std::memcmp(vertexMap, a_other.vertexMap, vertices * sizeof(std::uint16_t)) != 0) {
        return false;
    }
    const std::size_t weightCount = static_cast<std::size_t>(bonesPerVertex) * vertices;
    if (std::memcmp(weights, a_other.weights, weightCount * sizeof(float)) != 0) {
        return false;
    }
    std::size_t triListLen;
    if (strips == 0) {
        triListLen = triangles * 3u;
    } else {
        if (std::memcmp(stripLengths, a_other.stripLengths, strips * sizeof(std::uint16_t)) != 0) {
            return false;
        }
        triListLen = GetStripIndexCount();
    }
    if (std::memcmp(triList, a_other.triList, triListLen * sizeof(std::uint16_t)) != 0) {
        return false;
    }
    if ((bonePalette == nullptr) != (a_other.bonePalette == nullptr)) {
        return false;
    }
    if (bonePalette && std::memcmp(bonePalette, a_other.bonePalette, weightCount) != 0) {
        return false;
    }
    return true;
}

// Compares this skin partition object with another NiSkinPartition.
bool NiSkinPartition::IsEqual(NiObject* a_object)
{
    if (!NiObject::IsEqual(a_object)) {
        return false;
    }
    NiSkinPartition* other = static_cast<NiSkinPartition*>(a_object);
    const std::uint32_t count = numPartitions;
    if (count != other->numPartitions) {
        return false;
    }
    std::uint32_t i = 0;
    if (count > 0) {
        Partition* rhs = other->partitions;
        Partition* lhs = partitions;
        do {
            if (!lhs[i].IsEqual(rhs[i])) {
                return false;
            }
            ++i;
        } while (i < count);
    }
    return true;
}

// Destroys a skin partition record and releases its owned buffers.
NiSkinPartition::Partition::~Partition()
{
    NiFree(bones);
    NiFree(weights);
    NiFree(vertexMap);
    NiFree(bonePalette);
    NiFree(triList);
    NiFree(stripLengths);
    if (buffData) {
        g_rendererResourceManager->ReleaseTriShape(buffData);
    }
    buffData = nullptr;
}

// Replaces the partition's cached TriShape resource reference.
void NiSkinPartition::Partition::SetBuffData(BSGraphics::TriShape* a_buffData)
{
    if (buffData) {
        g_rendererResourceManager->ReleaseTriShape(buffData);
    }
    buffData = a_buffData;
    if (a_buffData) {
        g_rendererResourceManager->AddRefTriShape(a_buffData);
    }
}

// Remaps partition triangle indices through the vertex map.
void NiSkinPartition::Partition::RemapTriList()
{
    if (!triList || !vertexMap) {
        return;
    }
    const std::uint32_t indexCount = triangles * 3;
    for (std::uint32_t i = 0; i < indexCount; ++i) {
        triList[i] = vertexMap[triList[i]];
    }
}

// Loads a single skin partition and allocates its CPU/GPU geometry buffers.
void NiSkinPartition::Partition::LoadBinary(NiStream& a_stream, void* a_vb)
{
    ReadStreamValue(a_stream, vertices);
    ReadStreamValue(a_stream, triangles);
    ReadStreamValue(a_stream, numBones);
    ReadStreamValue(a_stream, strips);
    ReadStreamValue(a_stream, bonesPerVertex);

    bones = static_cast<std::uint16_t*>(NiAlloc(numBones * sizeof(std::uint16_t)));
    ReadStreamArray(*a_stream.iStr, bones, numBones);

    std::uint8_t hasVertexMap;
    ReadStreamValue(a_stream, hasVertexMap);
    if (hasVertexMap) {
        vertexMap = static_cast<std::uint16_t*>(NiAlloc(vertices * sizeof(std::uint16_t)));
        ReadStreamArray(*a_stream.iStr, vertexMap, vertices);
    }

    const std::uint32_t weightCount = static_cast<std::uint32_t>(bonesPerVertex) * vertices;
    std::uint8_t hasWeights;
    ReadStreamValue(a_stream, hasWeights);
    if (hasWeights) {
        weights = static_cast<float*>(NiAlloc(weightCount * sizeof(float)));
        ReadStreamArray(*a_stream.iStr, weights, weightCount);
    }

    std::uint32_t triListLen;
    if (strips == 0) {
        triListLen = triangles * 3;
    } else {
        stripLengths = static_cast<std::uint16_t*>(NiAlloc(strips * sizeof(std::uint16_t)));
        ReadStreamArray(*a_stream.iStr, stripLengths, strips);
        triListLen = GetStripIndexCount();
    }

    std::uint8_t hasTriList;
    ReadStreamValue(a_stream, hasTriList);
    if (hasTriList) {
        triList = static_cast<std::uint16_t*>(NiAlloc(triListLen * sizeof(std::uint16_t)));
        ReadStreamArray(*a_stream.iStr, triList, triListLen);
    }

    std::uint8_t hasPalette;
    ReadStreamValue(a_stream, hasPalette);
    if (hasPalette) {
        bonePalette = static_cast<std::uint8_t*>(NiAlloc(weightCount));
        ReadStreamArray(*a_stream.iStr, bonePalette, weightCount);
    }

    ReadStreamValue(a_stream, unk42);
    if (a_stream.header.version >= 0x4F) {
        ReadStreamValue(a_stream, unk43);
    }
    if (a_stream.header.version >= 0x64) {
        ReadStreamValue(a_stream, vertexDesc);
        auto* indices = static_cast<std::uint16_t*>(
            GetThreadScrapHeap(&MemoryManager::Instance())
                ->Allocate(triangles * 3 * sizeof(std::uint16_t), 8));
        ReadStreamArray(*a_stream.iStr, indices, triangles * 3);
        BSGraphics::TriShape* triShape =
            g_rendererResourceManager->CreateTriShape(a_vb, vertexDesc, indices, triangles * 3);
        SetBuffData(triShape);
        g_rendererResourceManager->ReleaseTriShape(triShape);
        GetThreadScrapHeap(&MemoryManager::Instance())->Deallocate(indices);
    }
}

// Releases CPU skinning arrays, optionally preserving vertex map and triangle list.
void NiSkinPartition::Partition::FreeArrays(bool a_keepVertexData)
{
    NiFree(weights);
    weights = nullptr;
    if (!a_keepVertexData) {
        NiFree(vertexMap);
        vertexMap = nullptr;
    }
    NiFree(bonePalette);
    bonePalette = nullptr;
    if (!a_keepVertexData) {
        NiFree(triList);
        triList = nullptr;
    }
}

// Replaces the skin partition array, releasing any previous partitions.
void NiSkinPartition::SetPartitions(Partition* a_partitions, std::uint32_t a_numPartitions)
{
    delete[] partitions;
    numPartitions = a_numPartitions;
    partitions = a_partitions;
}

// Submits a single skin partition to the renderer resource manager.
bool NiSkinPartition::DrawPartition(NiSkinPartition_DrawContext* a_context, std::uint32_t a_partitionIndex)
{
    Partition& partition = partitions[a_partitionIndex];
    if (g_skinPartitionDrawTable[a_context->passIndex][a_context->techniqueIndex][partition.unk42]) {
        a_context->handler->PrepareSkinData(
            a_context->geometry->skinInstance,
            &partition,
            a_context->geometry->worldTransform);

        if (a_context->geometry->GetDynamicData()) {
            const void* boneTransforms = a_context->geometry->GetDynamicData()->boneTransforms;
            g_rendererResourceManager->DrawTriShapeDynamic(
                partition.buffData,
                boneTransforms,
                nullptr,
                partition.triangles,
                a_context->drawFlags);
            return true;
        }

        g_rendererResourceManager->DrawTriShape(
            partition.buffData,
            nullptr,
            partition.triangles);
        return true;
    }

    return false;
}

// Normalizes the bone weights in this interaction list so their sum is 1.0.
void NiSkinPartition::VertexInteractions::NormalizeWeights()
{
    float totalWeight = 0.0f;
    for (std::uint32_t i = 0; i < count; ++i) {
        totalWeight += items[i].weight;
    }
    const float invTotal = 1.0f / totalWeight;
    for (std::uint32_t i = 0; i < count; ++i) {
        items[i].weight *= invTotal;
    }
}

// Appends every index in a_values matching a_target into this set.
void NiSkinPartition::IndexSet::CollectMatchingIndices(
    std::uint32_t        a_target,
    const std::uint32_t* a_values,
    std::uint32_t        a_count)
{
    for (std::uint32_t i = 0; i < a_count; ++i) {
        if (a_values[i] == a_target) {
            if (count == capacity) {
                Realloc(capacity > 0 ? capacity * 2 : 1);
            }
            data[count++] = static_cast<std::uint16_t>(i);
        }
    }
}
