// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSGeometry, BSGeometry::~BSGeometry, BSGeometry::GetRTTI, BSGeometry::AsGeometry, BSGeometry::LoadBinary, BSGeometry::LinkObject, BSGeometry::RegisterStreamables, BSGeometry::SaveBinary, BSGeometry::IsEqual, BSGeometry::ProcessClone, BSGeometry::PostLinkObject, BSGeometry::AttachProperty, BSGeometry::SetSelectiveUpdateFlags, BSGeometry::UpdateDownwardPass, BSGeometry::UpdateSelectedDownwardPass, BSGeometry::UpdateRigidDownwardPass, BSGeometry::UpdateWorldBound, BSGeometry::OnVisible, BSGeometry::AsMultiIndexTriShape, BSGeometry::AsSkinnedDecalTriShape, BSGeometry::Unk_37, NiPoint3, NiBound, NiPointer, BSShaderProperty, NiAlphaProperty, DeleteThis, DecRefCount, modelBound, center, radius, vertexDesc: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSGeometry::CopyMembers, alphaProperty, shaderProperty: CRASHLOGGER_PDB(59818@2026.10.24)
// BSMultiIndexTriShape, BSSkinnedDecalTriShape, NiPoint3, NiBound, NiPointer, BSShaderProperty, NiAlphaProperty: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BaseCopyMembers, CloneMember, SharedBlock140, AssignBound, refCount, pointer, unknown130, unknown140, unknown150, Unk_00: GUESS(low)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/f3staging/f3blk_008e0000_o2.cpp:22380 resembles NiPoint3::operator= (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstdint>
#include <intrin.h>
#include "declarations/NiAVObject.h"

class BSMultiIndexTriShape;
class BSSkinnedDecalTriShape;

struct NiPoint3
{
    NiPoint3& operator=(const NiPoint3& a_other)
    {
        x = a_other.x;
        y = a_other.y;
        z = a_other.z;
        return *this;
    }

    float x;                                  // 00
    float y;                                  // 04
    float z;                                  // 08
};

struct NiBound
{
    void AssignBound(const NiPoint3& a_center, float a_radius)
    {
        center = a_center;
        radius = a_radius;
    }

    NiPoint3 center;                          // 00
    float radius;                             // 0C
};

struct SharedBlock140
{
    std::uint32_t refCount;                   // 00
};

class NiAlphaProperty
{
public:
    virtual void Unk_00();                    // 00
    virtual void DeleteThis();                // 01
    NiAlphaProperty* CloneMember(NiCloningProcess& a_process);

    std::uint32_t refCount;                   // 08
};

class BSShaderProperty
{
public:
    virtual void Unk_00();                    // 00
    virtual void DeleteThis();                // 01
    BSShaderProperty* CloneMember(NiCloningProcess& a_process);

    void DecRefCount()
    {
        // volatile: atomic reference-count decrement shared across threads
        std::uint32_t count = static_cast<std::uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&refCount), -1) - 1);
        if (count == 0) {
            DeleteThis();
        }
    }

    std::uint32_t refCount;                   // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* a_object)
    {
        T* old = pointer;
        if (old != a_object) {
            if (a_object) {
                // volatile: atomic reference-count increment shared across threads
                _InterlockedIncrement(reinterpret_cast<volatile long*>(&a_object->refCount));
            }
            pointer = a_object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* pointer;                               // 00
};

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();                    // 00
    virtual const NiRTTI* GetRTTI() const;    // 02
    virtual BSGeometry* AsGeometry();         // 07
    virtual void LoadBinary(NiStream& a_stream);  // 18
    virtual void LinkObject(NiStream& a_stream);  // 19
    virtual bool RegisterStreamables(NiStream& a_stream);  // 1A
    virtual void SaveBinary(NiStream& a_stream);  // 1B
    virtual bool IsEqual(NiObject* a_object); // 1C
    virtual void ProcessClone(NiCloningProcess& a_cloning);  // 1D
    virtual void PostLinkObject(NiStream& a_stream);  // 1E
    virtual void AttachProperty(NiAlphaProperty* a_property);  // 27
    virtual void SetSelectiveUpdateFlags(bool& a_selectiveUpdate, bool a_selectiveUpdateTransforms, bool& a_rigid);  // 2B
    virtual void UpdateDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2);  // 2C
    virtual void UpdateSelectedDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2);  // 2D
    virtual void UpdateRigidDownwardPass(NiUpdateData& a_data, std::uint32_t a_arg2);  // 2E
    virtual void UpdateWorldBound();          // 2F
    virtual void OnVisible(NiCullingProcess& a_process);  // 34
    virtual BSMultiIndexTriShape* AsMultiIndexTriShape();  // 35
    virtual BSSkinnedDecalTriShape* AsSkinnedDecalTriShape();  // 36
    virtual void Unk_37();                    // 37

    void BaseCopyMembers(BSGeometry* a_dest, NiCloningProcess& a_process);
    void CopyMembers(BSGeometry* a_dest, NiCloningProcess& a_process);  // compared: 0xefc040

    NiBound modelBound;                       // 110
    NiPointer<NiAlphaProperty> alphaProperty; // 120
    NiPointer<BSShaderProperty> shaderProperty;  // 128
    std::uint8_t unknown130[0x10];            // 130
    SharedBlock140* unknown140;               // 140
    std::uint64_t vertexDesc;                 // 148
    std::uint8_t unknown150[0x8];             // 150
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");
