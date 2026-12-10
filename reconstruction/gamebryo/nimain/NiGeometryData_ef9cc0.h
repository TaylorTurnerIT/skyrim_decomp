// Source exposure: mixed (community headers, symbol tables, and pinned-image analysis).
// Code origin: declarations and layout from community headers, the CrashLogger layout and pinned-image analysis.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiGeometryData, NiPoint2, NiColorA, NiAdditionalGeometryData: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiGeometryData::vertices, ::id, ::dirtyFlags, ::dataFlags, ::bound, ::vertex, ::normal, ::color, ::texture, ::additionalGeomData, ::keepFlags, ::compressFlags, ::hasGeoData: CRASHLOGGER_PDB(59818@2026.10.24)
// NiGeometryData::Consistency, ::DataFlags, ::TPtrAllocation, ::LoadBinary, ::SaveBinary, ::IsEqual, ::CreateVertices, ::CreateNormals, ::StoreNormalBinormalTangent, ::ClearNormals, ::ClearColors, ::CreateColors, ::CreateTextures, ::AppendTextureSet, ::Replace, ::SetConsistency, ::MarkAsChanged, ::SetData, ::IndexSort, ::VertexCompare, ::AllocateVertices, ::AllocateNormals, ::AllocateColors, ::AllocateTextures, ::DeallocateVertices, ::DeallocateNormals, ::DeallocateColors, ::DeallocateTextures, ::IndexQSort, ::ChoosePivot: SYMBOLS(tesv-2013-map) SYMBOLS(fo4-pdb)
// NiGeometryData::GetActiveVertexCount, ::SetActiveVertexCount, ::AsTriStripsData, ::AsTriShapeData, ::unk50, ::unk63: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiBound::ComputeFromData: SYMBOLS(tesv-2013-map) SYMBOLS(fo4-pdb)
// NiBound::LoadBound, ::SaveBound, NiColorA::LoadColors, ::SaveColors, NiAdditionalGeometryData::isPacked, NiAdditionalGeometryData::unk10, NiAdditionalGeometryData::unk18, NiStream::unk08, NiGeometryData::vbLock, NiRefObject::ms_totalObjects: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

#include "bscore/BSReadWriteLock.h"
#include "bscore/MemoryManager.h"
#include "gamebryo/nimain/NiObject.h"
#include "gamebryo/nimain/NiPointer_ef9cc0.h"
#include "gamebryo/nimain/NiTransform_f09600.h"
#include "gamebryo/nimain/NiStream_f06bd0.h"

class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriShapeData;
class NiTriStrips;
class NiTriStripsData;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class bhkAttachmentCollisionObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkRigidBody;

void* NiMalloc(std::size_t a_sizeInBytes);

class NiPoint2
{
public:
    float x;  // 00
    float y;  // 04
};
static_assert(sizeof(NiPoint2) == 0x08, "NiPoint2 size");

struct NiColorA
{
    static void LoadColors(NiStream& a_stream, NiColorA* a_colors, std::uint32_t a_count);
    static void SaveColors(NiStream& a_stream, const NiColorA* a_colors, std::uint32_t a_count);

    float red;    // 00
    float green;  // 04
    float blue;   // 08
    float alpha;  // 0C
};
static_assert(sizeof(NiColorA) == 0x10, "NiColorA size");

class NiAdditionalGeometryData : public NiObject
{
public:
    bool IsPacked() const noexcept { return isPacked; }

    std::uint8_t unk10[7];  // 10
    bool isPacked;          // 17
    std::uint8_t unk18[0x20];  // 18
};
static_assert(offsetof(NiAdditionalGeometryData, isPacked) == 0x17, "isPacked offset");
static_assert(sizeof(NiAdditionalGeometryData) == 0x38, "NiAdditionalGeometryData size");

class NiGeometryData : public NiObject
{
public:
    enum Consistency : std::uint16_t
    {
        MUTABLE = 0x0000,
        STATIC = 0x4000,
        VOLATILE = 0x8000,
        CONSISTENCY_MASK = 0x7000
    };

    enum DataFlags : std::uint16_t
    {
        NBT_METHOD_NONE = 0x0000,
        NBT_METHOD_NDL = 0x1000,
        NBT_METHOD_DEPRECATED = 0x2000,
        NBT_METHOD_ATI = 0x3000,
        NBT_METHOD_MASK = 0xF000,
        TEXTURE_SET_MASK = 0x0001
    };

    template <class T>
    struct TPtrAllocation
    {
        TPtrAllocation(T* a_ptr = nullptr) noexcept : _ptr(a_ptr) {}
        operator T*() const noexcept { return _ptr; }
        T* _ptr;
    };

    ~NiGeometryData() override;                                             // 00
    void LoadBinary(NiStream& a_stream) override;                           // 18
    void SaveBinary(NiStream& a_stream) override;                           // 1B
    bool IsEqual(NiObject* a_object) override;                              // 1C

    virtual void SetActiveVertexCount(std::uint16_t a_count);               // 25
    virtual std::uint16_t GetActiveVertexCount() const;                     // 26
    virtual NiTriStripsData* AsTriStripsData();                             // 27
    virtual NiTriShapeData* AsTriShapeData();                               // 28

    void CreateVertices(bool a_initialize);
    void CreateNormals(bool a_initialize);
    void StoreNormalBinormalTangent(std::uint32_t a_nbtMethod);
    void ClearNormals();
    void ClearColors();
    void CreateColors(bool a_initialize);
    void CreateTextures(bool a_initialize, std::uint16_t a_sets);
    void AppendTextureSet(const NiPoint2* a_uvs);
    void Replace(std::uint16_t a_vertices, NiPoint3* a_vertex, NiPoint3* a_normal,
        NiColorA* a_color, NiPoint2* a_texture, std::uint16_t a_numTextureSets,
        std::uint16_t a_nbtMethod);
    void SetConsistency(Consistency a_consistency);
    void MarkAsChanged(std::uint16_t a_flags);
    void SetData(std::uint16_t a_vertices, NiPoint3* a_vertex, NiPoint3* a_normal,
        NiColorA* a_color, NiPoint2* a_texture, std::uint16_t a_numTextureSets,
        std::uint16_t a_nbtMethod);
    void IndexSort(std::uint16_t*& a_index0, std::uint16_t*& a_index1, std::uint8_t a_mask) const;
    int VertexCompare(std::uint16_t a_v0, std::uint16_t a_v1, const NiPoint3* a_vertex,
        const NiPoint3* a_normal, const NiColorA* a_color, const NiPoint2* a_texture) const;

    static TPtrAllocation<NiPoint3> AllocateVertices(std::uint32_t a_count, std::uint32_t a_alignment, bool a_align);
    static TPtrAllocation<NiPoint3> AllocateNormals(std::uint32_t a_count, std::uint32_t a_alignment, bool a_align);
    static TPtrAllocation<NiColorA> AllocateColors(std::uint32_t a_count, std::uint32_t a_alignment, bool a_align);
    static TPtrAllocation<NiPoint2> AllocateTextures(std::uint32_t a_count, std::uint32_t a_alignment, bool a_align);

    static void DeallocateVertices(TPtrAllocation<NiPoint3>& a_alloc);
    static void DeallocateNormals(TPtrAllocation<NiPoint3>& a_alloc);
    static void DeallocateColors(TPtrAllocation<NiColorA>& a_alloc);
    static void DeallocateTextures(TPtrAllocation<NiPoint2>& a_alloc);

    void IndexQSort(std::uint16_t* a_index, std::int32_t a_left, std::int32_t a_right,
        const NiPoint3* a_vertex, const NiPoint3* a_normal, const NiColorA* a_color,
        const NiPoint2* a_texture) const;
    std::int32_t ChoosePivot(std::uint16_t* a_index, std::int32_t a_left, std::int32_t a_right,
        const NiPoint3* a_vertex, const NiPoint3* a_normal, const NiColorA* a_color,
        const NiPoint2* a_texture) const;

    std::uint16_t vertices;                                 // 10
    std::uint16_t id;                                       // 12
    std::uint16_t dirtyFlags;                               // 14
    std::uint16_t dataFlags;                                // 16
    NiBound bound;                                          // 18
    NiPoint3* vertex;                                       // 28
    TPtrAllocation<NiPoint3> normal;                        // 30
    TPtrAllocation<NiColorA> color;                         // 38
    NiPoint2* texture;                                      // 40
    BSReadWriteLock vbLock;                                 // 48
    std::uint32_t unk50;                                    // 50
    NiPointer<NiAdditionalGeometryData> additionalGeomData; // 58
    std::uint8_t keepFlags;                                 // 60
    std::uint8_t compressFlags;                             // 61
    bool hasGeoData;                                        // 62
    std::uint8_t unk63;                                     // 63
};
static_assert(offsetof(NiGeometryData, bound) == 0x18, "NiGeometryData::bound offset");
static_assert(offsetof(NiGeometryData, vbLock) == 0x48, "NiGeometryData::vbLock offset");
static_assert(offsetof(NiGeometryData, unk50) == 0x50, "NiGeometryData::unk50 offset");
static_assert(offsetof(NiGeometryData, additionalGeomData) == 0x58, "NiGeometryData::additionalGeomData offset");
static_assert(offsetof(NiGeometryData, keepFlags) == 0x60, "NiGeometryData::keepFlags offset");
static_assert(sizeof(NiGeometryData) == 0x68, "NiGeometryData size");
