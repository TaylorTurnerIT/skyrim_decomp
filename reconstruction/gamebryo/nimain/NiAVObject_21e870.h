// Source exposure: mixed (community headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiObject, NiAVObject, NiNode, BGSDecalManager, BSGeometry: EXE_RTTI
// NiPointer, NiTArray: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// AsNode, AsGeometry, _ptr, children, _data, _capacity, _freeIdx, BSVisitControl, kContinue, kStop, TraverseScenegraphGeometries: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// RemoveDecalsVisitor, BGSDecalManager::Function1ffc40, g_decalManager21a3df8, Slot04, Slot05, Slot06, arrayVtable, Slot01, Slot02, unk00, unk0C, unk14, unk28, unk38, unk104, flags108, refCount08, unkF4: GUESS(low)
// NiPoint3::x, NiPoint3::y, NiPoint3::z, NiTransform::rotate, NiObjectNET::name, NiObjectNET::controllers, NiObjectNET::extra, NiAVObject::parent, NiAVObject::collisionObject, NiAVObject::local, NiAVObject::world, NiAVObject::previousWorld, NiAVObject::worldBound, NiAVObject::userData, NiAVObject::fadeAmount, NiTransform, NiTransform::translate, NiTransform::scale, NiBound, NiBound::center, NiBound::radius: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstddef>
#include <cstdint>

class NiNode;

enum class BSVisitControl : std::uint32_t
{
    kContinue = 0,
    kStop = 1,
};

struct NiPoint3
{
    // 00
    float x;
    // 04
    float y;
    // 08
    float z;
};

struct NiTransform
{
    // 00
    float rotate[0x9];
    // 24
    NiPoint3 translate;
    // 30
    float scale;
};
static_assert(sizeof(NiTransform) == 0x34, "transform size");

struct NiBound
{
    // 00
    NiPoint3 center;
    // 0C
    float radius;
};

template <class T>
class NiPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;
};

// An engine array; its used length is kept in _freeIdx.
template <class T>
class NiTArray
{
public:
    void*         arrayVtable;
    T*            _data;
    std::uint16_t _capacity;
    std::uint16_t _freeIdx;
    std::uint8_t  unk14[0x4];
};

class NiAVObject;
class BSGeometry;

class BGSDecalManager
{
public:
    // Detaches the decals that sit on a piece of geometry.
    void Function1ffc40(BSGeometry* geometry);
};

extern BGSDecalManager* g_decalManager21a3df8;

class NiObject
{
public:
    virtual ~NiObject();              // 00
    virtual void    Slot01();         // 01
    virtual void    Slot02();         // 02
    virtual NiNode* AsNode();         // 03
    virtual void    Slot04();         // 04
    virtual void    Slot05();         // 05
    virtual void    Slot06();         // 06
    virtual BSGeometry* AsGeometry(); // 07

    // 08
    std::int32_t refCount08;
    // 0C
    std::uint32_t unk0C;
};

class NiAVObject : public NiObject
{
public:
    // 10
    void* name;
    // 18
    void* controllers;
    // 20
    void* extra;
    // 28
    std::uint8_t unk28[0x8];
    // 30
    NiNode* parent;
    // 38
    std::uint8_t unk38[0x8];
    // 40
    void* collisionObject;
    // 48
    NiTransform local;
    // 7C
    NiTransform world;
    // B0
    NiTransform previousWorld;
    // E4
    NiBound worldBound;
    // F4
    float unkF4;
    // F8
    void* userData;
    // 100
    float fadeAmount;
    // 104
    std::uint32_t unk104;
    // 108
    std::uint64_t flags108;
};
static_assert(0x110 == sizeof(NiAVObject), "scene object part ends at 0x110");

class NiNode : public NiAVObject
{
public:
    // 110
    NiTArray<NiPointer<NiAVObject>> children;
};
static_assert(0x122 == offsetof(NiNode, children) + offsetof(NiTArray<NiPointer<NiAVObject>>, _freeIdx), "child count sits at 0x122");

// Calls the visitor on every geometry below an object, depth first, until a
// visitor asks to stop.
template <class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* object, Visitor& visitor)
{
    BSVisitControl result = BSVisitControl::kContinue;
    if (object) {
        BSGeometry* geometry = object->AsGeometry();
        if (geometry) {
            result = visitor(geometry);
        } else {
            NiNode* node = object->AsNode();
            if (node) {
                const std::uint32_t count = node->children._freeIdx;
                for (std::uint32_t i = 0; i < count && result != BSVisitControl::kStop; ++i) {
                    result = TraverseScenegraphGeometries(node->children._data[i].get(), visitor);
                }
            }
        }
    }
    return result;
}

// Hands each geometry to the decal manager, which detaches the decals on it;
// the walk always goes on.
struct RemoveDecalsVisitor
{
    BSVisitControl operator()(BSGeometry* geometry) const
    {
        g_decalManager21a3df8->Function1ffc40(geometry);
        return BSVisitControl::kContinue;
    }
};
