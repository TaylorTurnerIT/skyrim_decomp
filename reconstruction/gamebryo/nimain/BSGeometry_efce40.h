// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSGeometry, BSGeometry::~BSGeometry, BSGeometry::GetRTTI, BSGeometry::AsGeometry, BSGeometry::LoadBinary, BSGeometry::LinkObject, BSGeometry::RegisterStreamables, BSGeometry::SaveBinary, BSGeometry::IsEqual, BSGeometry::ProcessClone, BSGeometry::PostLinkObject, BSGeometry::AttachProperty, BSGeometry::SetSelectiveUpdateFlags, BSGeometry::UpdateDownwardPass, BSGeometry::UpdateSelectedDownwardPass, BSGeometry::UpdateRigidDownwardPass, BSGeometry::UpdateWorldBound, BSGeometry::OnVisible, BSGeometry::AsMultiIndexTriShape, BSGeometry::AsSkinnedDecalTriShape, BSGeometry::Unk_37, NiProperty, NiSkinInstance, NiPointer, DeleteThis, DecRefCount, properties, skinInstance: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSGeometry::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// BSMultiIndexTriShape, BSSkinnedDecalTriShape, NiProperty, NiSkinInstance, NiPointer: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// SharedBlock140, refCount, pointer, unknown110, unknown138, unknown140, unknown148, Unk_00: GUESS(low)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/f3staging/f3blk_004c0000_o2.cpp:18771 resembles NiPointer::~NiPointer (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstdint>
#include <intrin.h>
#include "declarations/NiAVObject.h"

class BSMultiIndexTriShape;
class BSSkinnedDecalTriShape;

struct SharedBlock140
{
    std::uint32_t refCount;                   // 00
};
static_assert(sizeof(SharedBlock140) == 4, "SharedBlock140 size");

class NiProperty
{
public:
    virtual void Unk_00();                    // 00
    virtual void DeleteThis();                // 01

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

class NiSkinInstance
{
public:
    virtual void Unk_00();                    // 00
    virtual void DeleteThis();                // 01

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
    ~NiPointer()
    {
        T* ptr = pointer;
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* pointer;                               // 00
};

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();                    // compared: 0xefce40 (scalar deleting destructor)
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

    std::uint8_t unknown110[0x10];            // 110
    NiPointer<NiProperty> properties[2];      // 120
    NiPointer<NiSkinInstance> skinInstance;   // 130
    std::uint64_t unknown138;                 // 138
    SharedBlock140* unknown140;               // 140
    std::uint8_t unknown148[0x10];            // 148
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");
