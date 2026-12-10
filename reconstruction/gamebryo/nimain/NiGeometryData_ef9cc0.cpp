// Source exposure: mixed (community headers, symbol tables, and pinned-image analysis).
// Code origin: original reconstruction from pinned-image analysis.
// Adapted bodies: none
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast-reconstruction.json
// 0xefac20 NiGeometryData::ClearNormals
// 0xefac80 NiGeometryData::ClearColors
// 0xefadb0 NiGeometryData::CreateTextures
// 0xefae50 NiGeometryData::AppendTextureSet
// 0xefb0b0 NiGeometryData::SetConsistency
// 0xefb0e0 NiGeometryData::MarkAsChanged
// 0xefb150 NiGeometryData::SetData
// 0xefb210 NiGeometryData::IndexSort
// 0xefb320 NiGeometryData::VertexCompare
// 0xefb480 NiGeometryData::AllocateVertices
// 0xefb4f0 NiGeometryData::AllocateNormals
// 0xefb560 NiGeometryData::AllocateColors
// 0xefb5f0 NiGeometryData::AllocateTextures
// 0xefb660 NiGeometryData::DeallocateVertices
// 0xefb6c0 NiGeometryData::DeallocateNormals
// 0xefb720 NiGeometryData::DeallocateColors
// 0xefb780 NiGeometryData::DeallocateTextures
// 0xefb9c0 NiGeometryData::IndexQSort
// 0xefbcf0 NiGeometryData::ChoosePivot
// 0xefa980 NiGeometryData::CreateVertices
// 0xefaa20 NiGeometryData::CreateNormals
#include "NiGeometryData_ef9cc0.h"

// Frees normal buffer storage and clears the normal pointer.
void NiGeometryData::ClearNormals()
{
    DeallocateNormals(normal);
}

// Frees color buffer storage and clears the color pointer.
void NiGeometryData::ClearColors()
{
    DeallocateColors(color);
}

// Allocates the UV texture coordinate buffer if absent and optionally zero-initializes it.
void NiGeometryData::CreateTextures(bool a_initialize, std::uint16_t)
{
    if (texture == nullptr) {
        texture = AllocateTextures(vertices, 4, true)._ptr;
        dataFlags |= 1;
    }

    if (a_initialize) {
        std::memset(texture, 0, static_cast<std::size_t>(vertices) * sizeof(NiPoint2));
    }
}

// Allocates the UV buffer if absent and copies a set of texture coordinates into it.
void NiGeometryData::AppendTextureSet(const NiPoint2* a_uvs)
{
    if (texture == nullptr) {
        texture = AllocateTextures(vertices, 4, true)._ptr;
        dataFlags |= 1;

        const std::size_t size = static_cast<std::size_t>(vertices) * sizeof(NiPoint2);
        memcpy_s(texture, size, a_uvs, size);
    }
}

// Updates the consistency flags unless additional geometry data is packed.
void NiGeometryData::SetConsistency(Consistency a_consistency)
{
    if (additionalGeomData != nullptr && additionalGeomData->isPacked) {
        return;
    }

    dirtyFlags &= 0x8FFF;
    dirtyFlags |= static_cast<std::uint16_t>(a_consistency);
}

// Marks the given dirty flags unless additional geometry data is packed.
void NiGeometryData::MarkAsChanged(std::uint16_t a_flags)
{
    if (additionalGeomData != nullptr && additionalGeomData->isPacked) {
        return;
    }

    dirtyFlags |= (a_flags & 0x0FFF);
}

// Sets buffer pointers, vertex count, and format flags without freeing old buffers, then updates bounds.
void NiGeometryData::SetData(
    std::uint16_t a_vertices,
    NiPoint3* a_vertex,
    NiPoint3* a_normal,
    NiColorA* a_color,
    NiPoint2* a_texture,
    std::uint16_t a_numTextureSets,
    std::uint16_t a_nbtMethod)
{
    color = a_color;
    texture = a_texture;
    vertices = a_vertices;
    dataFlags = (dataFlags & 0x0FFE) | (a_numTextureSets & 1) | a_nbtMethod;
    vertex = a_vertex;
    normal = a_normal;

    const std::uint16_t active = GetActiveVertexCount();
    if (active != 0 && vertex != nullptr) {
        bound.ComputeFromData(active, vertex);
    }
}

// Allocates forward and inverse vertex permutation arrays and sorts indices by masked attributes.
void NiGeometryData::IndexSort(std::uint16_t*& a_index0, std::uint16_t*& a_index1, std::uint8_t a_mask) const
{
    const std::uint16_t count = vertices;
    const std::size_t size = static_cast<std::size_t>(count) * sizeof(std::uint16_t);
    a_index0 = static_cast<std::uint16_t*>(NiMalloc(size));
    a_index1 = static_cast<std::uint16_t*>(NiMalloc(size));

    for (std::uint16_t i = 0; i < count; ++i) {
        a_index0[i] = i;
    }

    const NiPoint3* sortVertices = nullptr;
    const NiPoint3* sortNormals = nullptr;
    const NiColorA* sortColors = nullptr;
    const NiPoint2* sortTextures = nullptr;

    if (a_mask & 1) {
        sortVertices = vertex;
    }
    if (a_mask & 2) {
        sortNormals = normal;
    }
    if (a_mask & 4) {
        sortColors = color;
    }
    if (a_mask & 8) {
        sortTextures = texture;
    }

    IndexQSort(a_index0, 0, count - 1, sortVertices, sortNormals, sortColors, sortTextures);

    for (std::uint16_t i = 0; i < count; ++i) {
        a_index1[a_index0[i]] = i;
    }
}

// Lexicographically compares two vertices across position, normal, color, and texture buffers.
int NiGeometryData::VertexCompare(
    std::uint16_t a_v0,
    std::uint16_t a_v1,
    const NiPoint3* a_vertex,
    const NiPoint3* a_normal,
    const NiColorA* a_color,
    const NiPoint2* a_texture) const
{
    if (a_vertex != nullptr) {
        const auto* const lhs = reinterpret_cast<const float*>(&a_vertex[a_v0]);
        const auto* const rhs = reinterpret_cast<const float*>(&a_vertex[a_v1]);
        for (std::uint32_t i = 0; i < 3; ++i) {
            if (lhs[i] < rhs[i]) {
                return -1;
            }
            if (lhs[i] > rhs[i]) {
                return 1;
            }
        }
    }

    if (a_normal != nullptr) {
        const auto* const n0 = reinterpret_cast<const float*>(&a_normal[a_v0]);
        const auto* const n1 = reinterpret_cast<const float*>(&a_normal[a_v1]);
        for (std::uint32_t i = 0; i < 3; ++i) {
            if (n0[i] < n1[i]) {
                return -1;
            }
            if (n0[i] > n1[i]) {
                return 1;
            }
        }
    }

    if (a_color != nullptr) {
        const auto* const c0 = reinterpret_cast<const float*>(&a_color[a_v0]);
        const auto* const c1 = reinterpret_cast<const float*>(&a_color[a_v1]);
        for (std::uint32_t i = 0; i < 4; ++i) {
            if (c0[i] < c1[i]) {
                return -1;
            }
            if (c0[i] > c1[i]) {
                return 1;
            }
        }
    }

    if (a_texture != nullptr) {
        const auto* const t0 = reinterpret_cast<const float*>(&a_texture[a_v0]);
        const auto* const t1 = reinterpret_cast<const float*>(&a_texture[a_v1]);
        for (std::uint32_t i = 0; i < 2; ++i) {
            if (t0[i] < t1[i]) {
                return -1;
            }
            if (t0[i] > t1[i]) {
                return 1;
            }
        }
    }

    return 0;
}

// Allocates storage for a vertex position array.
NiGeometryData::TPtrAllocation<NiPoint3> NiGeometryData::AllocateVertices(
    std::uint32_t a_count,
    std::uint32_t a_alignment,
    bool)
{
    const std::uint32_t size = a_count * 12;
    auto* const ptr = static_cast<NiPoint3*>(
        MemoryManager::Instance().Allocate(size, a_alignment, true));
    return TPtrAllocation<NiPoint3>(ptr);
}

// Allocates storage for a vertex normal array.
NiGeometryData::TPtrAllocation<NiPoint3> NiGeometryData::AllocateNormals(
    std::uint32_t a_count,
    std::uint32_t a_alignment,
    bool)
{
    const std::uint32_t size = a_count * 12;
    auto* const ptr = static_cast<NiPoint3*>(
        MemoryManager::Instance().Allocate(size, a_alignment, true));
    return TPtrAllocation<NiPoint3>(ptr);
}

// Allocates zero-initialized storage for a vertex color array.
NiGeometryData::TPtrAllocation<NiColorA> NiGeometryData::AllocateColors(
    std::uint32_t a_count,
    std::uint32_t a_alignment,
    bool)
{
    const std::uint32_t size = a_count * 16;
    auto* const ptr = static_cast<NiColorA*>(
        MemoryManager::Instance().Allocate(size, a_alignment, true));
    if (ptr != nullptr && size != 0) {
        std::memset(ptr, 0, size);
    }
    return TPtrAllocation<NiColorA>(ptr);
}

// Allocates storage for a texture coordinate array.
NiGeometryData::TPtrAllocation<NiPoint2> NiGeometryData::AllocateTextures(
    std::uint32_t a_count,
    std::uint32_t a_alignment,
    bool)
{
    const std::uint32_t size = a_count * 8;
    auto* const ptr = static_cast<NiPoint2*>(
        MemoryManager::Instance().Allocate(size, a_alignment, true));
    return TPtrAllocation<NiPoint2>(ptr);
}

// Deallocates a vertex buffer allocation and clears its pointer.
void NiGeometryData::DeallocateVertices(TPtrAllocation<NiPoint3>& a_alloc)
{
    void* const ptr = a_alloc._ptr;
    MemoryManager::Instance().Deallocate(ptr, true);
    a_alloc._ptr = nullptr;
}

// Deallocates a normal buffer allocation and clears its pointer.
void NiGeometryData::DeallocateNormals(TPtrAllocation<NiPoint3>& a_alloc)
{
    void* const ptr = a_alloc._ptr;
    MemoryManager::Instance().Deallocate(ptr, true);
    a_alloc._ptr = nullptr;
}

// Deallocates a color buffer allocation and clears its pointer.
void NiGeometryData::DeallocateColors(TPtrAllocation<NiColorA>& a_alloc)
{
    void* const ptr = a_alloc._ptr;
    MemoryManager::Instance().Deallocate(ptr, true);
    a_alloc._ptr = nullptr;
}

// Deallocates a texture coordinate buffer allocation and clears its pointer.
void NiGeometryData::DeallocateTextures(TPtrAllocation<NiPoint2>& a_alloc)
{
    void* const ptr = a_alloc._ptr;
    MemoryManager::Instance().Deallocate(ptr, true);
    a_alloc._ptr = nullptr;
}

// IndexQSort behaviour: GUESS(low); sorts the vertex index slice [a_left, a_right] with a quicksort-like partition.
void NiGeometryData::IndexQSort(
    std::uint16_t* a_index,
    std::int32_t a_left,
    std::int32_t a_right,
    const NiPoint3* a_vertex,
    const NiPoint3* a_normal,
    const NiColorA* a_color,
    const NiPoint2* a_texture) const
{
    while (a_right > a_left) {
        std::int32_t j = a_right + 1;
        std::int32_t i = a_left - 1;
        const std::uint16_t pivot = static_cast<std::uint16_t>(
            ChoosePivot(a_index, a_left, a_right, a_vertex, a_normal, a_color, a_texture));

        for (;;) {
            do {
                --j;
            } while (VertexCompare(pivot, a_index[j], a_vertex, a_normal, a_color, a_texture) < 0);

            do {
                ++i;
            } while (VertexCompare(a_index[i], pivot, a_vertex, a_normal, a_color, a_texture) < 0);

            if (i >= j) {
                break;
            }

            const std::uint16_t temp = a_index[i];
            a_index[i] = a_index[j];
            a_index[j] = temp;
        }

        if (j == a_right) {
            IndexQSort(a_index, a_left, j - 1, a_vertex, a_normal, a_color, a_texture);
        }

        IndexQSort(a_index, a_left, j, a_vertex, a_normal, a_color, a_texture);
        a_left = j + 1;
    }
}

// ChoosePivot behaviour: GUESS(low); picks a pivot vertex index from [a_left, a_right].
std::int32_t NiGeometryData::ChoosePivot(
    std::uint16_t* a_index,
    std::int32_t a_left,
    std::int32_t a_right,
    const NiPoint3* a_vertex,
    const NiPoint3* a_normal,
    const NiColorA* a_color,
    const NiPoint2* a_texture) const
{
    const std::int32_t mid = (a_left + a_right) >> 1;
    const std::uint16_t midIdx = a_index[mid];
    const std::uint16_t leftIdx = a_index[a_left];
    const std::uint16_t rightIdx = a_index[a_right];

    if (VertexCompare(leftIdx, midIdx, a_vertex, a_normal, a_color, a_texture) < 0) {
        if (VertexCompare(midIdx, rightIdx, a_vertex, a_normal, a_color, a_texture) < 0) {
            return midIdx;
        }
        if (VertexCompare(leftIdx, rightIdx, a_vertex, a_normal, a_color, a_texture) < 0) {
            return rightIdx;
        }
        return leftIdx;
    }

    if (VertexCompare(leftIdx, rightIdx, a_vertex, a_normal, a_color, a_texture) < 0) {
        return leftIdx;
    }
    if (VertexCompare(midIdx, rightIdx, a_vertex, a_normal, a_color, a_texture) < 0) {
        return rightIdx;
    }
    return midIdx;
}

// Allocates vertex storage when missing and optionally clears it to zero.
void NiGeometryData::CreateVertices(bool a_initialize)
{
    if (vertex == nullptr) {
        vertex = AllocateVertices(vertices, 0x10, true);
    }

    if (a_initialize) {
        std::memset(vertex, 0, static_cast<std::size_t>(vertices) * sizeof(NiPoint3));
    }
}

// Allocates normal storage (with binormals/tangents if enabled) and optionally clears it to zero.
void NiGeometryData::CreateNormals(bool a_initialize)
{
    const std::uint32_t factor = ((dataFlags & NBT_METHOD_MASK) == NBT_METHOD_NONE) ? 1 : 3;
    if (normal == nullptr) {
        const std::uint32_t count = vertices * factor;
        normal = AllocateNormals(count, 4, true);
    }

    if (a_initialize) {
        std::memset(normal, 0, static_cast<std::size_t>(vertices) * factor * 12);
    }
}
