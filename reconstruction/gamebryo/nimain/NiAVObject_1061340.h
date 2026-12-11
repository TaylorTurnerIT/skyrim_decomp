// Source exposure: mixed (community headers; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; names as labelled below
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiObject, NiAVObject, NiNode: EXE_RTTI
// NiPointer, NiTArray: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// AsNode, _ptr, children, _data, _capacity, _freeIdx: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// WalkResult1061340, kContinue, kStop, NiAVObject::Visit1061340, SceneVisitor1061340, SceneVisitor1061340::operator(), kSkipChildren, arrayVtable, Slot01, Slot02, unk00, unk0C, unk14, unk28, unk38, unk104, flags108, refCount08, unkF4: GUESS(low)
// NiPoint3::x, NiPoint3::y, NiPoint3::z, NiTransform::rotate, NiObjectNET::name, NiObjectNET::controllers, NiObjectNET::extra, NiAVObject::parent, NiAVObject::collisionObject, NiAVObject::local, NiAVObject::world, NiAVObject::previousWorld, NiAVObject::worldBound, NiAVObject::userData, NiAVObject::fadeAmount, NiTransform, NiTransform::translate, NiTransform::scale, NiBound, NiBound::center, NiBound::radius: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
#pragma once

#include <cstddef>
#include <cstdint>

class NiNode;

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

enum class WalkResult1061340 : std::uint32_t
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};

class NiAVObject;

// Per-object callback of a scene graph walk.
struct SceneVisitor1061340
{
    WalkResult1061340 operator()(NiAVObject* object);

    void* unk00;
};

class NiObject
{
public:
    virtual ~NiObject();              // 00
    virtual void    Slot01();         // 01
    virtual void    Slot02();         // 02
    virtual NiNode* AsNode();         // 03

    // 08
    std::int32_t refCount08;
    // 0C
    std::uint32_t unk0C;
};

class NiAVObject : public NiObject
{
public:
    // Walks a scene graph depth first, letting the visitor stop the walk or skip the children of an object.
    static WalkResult1061340 Visit1061340(NiAVObject* object, SceneVisitor1061340& visitor);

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
