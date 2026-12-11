// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSGeometry, BSGeometry::~BSGeometry, BSGeometry::GetRTTI, BSGeometry::AsGeometry, BSGeometry::LoadBinary, BSGeometry::LinkObject, BSGeometry::RegisterStreamables, BSGeometry::SaveBinary, BSGeometry::IsEqual, BSGeometry::ProcessClone, BSGeometry::PostLinkObject, BSGeometry::AttachProperty, BSGeometry::SetSelectiveUpdateFlags, BSGeometry::UpdateDownwardPass, BSGeometry::UpdateSelectedDownwardPass, BSGeometry::UpdateRigidDownwardPass, BSGeometry::UpdateWorldBound, BSGeometry::OnVisible, BSGeometry::AsMultiIndexTriShape, BSGeometry::AsSkinnedDecalTriShape, BSGeometry::Unk_37, NiStream, NiSkinInstance, BSShaderProperty, NiPointer, DeleteThis, DecRefCount, SetupGeometry, skinInstance: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiStream::GetObjectFromLinkID, shaderProperty: CRASHLOGGER_PDB(59818@2026.10.24)
// BSMultiIndexTriShape, BSSkinnedDecalTriShape, NiStream, NiSkinInstance, BSShaderProperty, NiPointer: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// refCount, pointer, unknown110, unknown138, Unk_00, Unk_02, Unk_03, Unk_04, Unk_05, Unk_06, Unk_07, Unk_08, Unk_09, Unk_0A, Unk_0B, Unk_0C, Unk_0D, Unk_0E, Unk_0F, Unk_10, Unk_11, Unk_12, Unk_13, Unk_14, Unk_15, Unk_16, Unk_17, Unk_18, Unk_19, Unk_1A, Unk_1B, Unk_1C, Unk_1D, Unk_1E, Unk_1F, Unk_20, Unk_21, Unk_22, Unk_23, Unk_24, Unk_25, Unk_26: GUESS(low)
#pragma once

#include <cstdint>
#include <intrin.h>
#include "declarations/NiAVObject.h"

class BSMultiIndexTriShape;
class BSSkinnedDecalTriShape;
class BSGeometry;

class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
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

class BSShaderProperty
{
public:
    virtual void Unk_00();                    // 00
    virtual void DeleteThis();                // 01
    virtual void Unk_02();                    // 02
    virtual void Unk_03();                    // 03
    virtual void Unk_04();                    // 04
    virtual void Unk_05();                    // 05
    virtual void Unk_06();                    // 06
    virtual void Unk_07();                    // 07
    virtual void Unk_08();                    // 08
    virtual void Unk_09();                    // 09
    virtual void Unk_0A();                    // 0A
    virtual void Unk_0B();                    // 0B
    virtual void Unk_0C();                    // 0C
    virtual void Unk_0D();                    // 0D
    virtual void Unk_0E();                    // 0E
    virtual void Unk_0F();                    // 0F
    virtual void Unk_10();                    // 10
    virtual void Unk_11();                    // 11
    virtual void Unk_12();                    // 12
    virtual void Unk_13();                    // 13
    virtual void Unk_14();                    // 14
    virtual void Unk_15();                    // 15
    virtual void Unk_16();                    // 16
    virtual void Unk_17();                    // 17
    virtual void Unk_18();                    // 18
    virtual void Unk_19();                    // 19
    virtual void Unk_1A();                    // 1A
    virtual void Unk_1B();                    // 1B
    virtual void Unk_1C();                    // 1C
    virtual void Unk_1D();                    // 1D
    virtual void Unk_1E();                    // 1E
    virtual void Unk_1F();                    // 1F
    virtual void Unk_20();                    // 20
    virtual void Unk_21();                    // 21
    virtual void Unk_22();                    // 22
    virtual void Unk_23();                    // 23
    virtual void Unk_24();                    // 24
    virtual void Unk_25();                    // 25
    virtual void Unk_26();                    // 26
    virtual bool SetupGeometry(BSGeometry* a_geometry);  // 27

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
    virtual void LinkObject(NiStream& a_stream);  // compared: 0xefc290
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

    std::uint8_t unknown110[0x18];            // 110
    NiPointer<BSShaderProperty> shaderProperty;  // 128
    NiPointer<NiSkinInstance> skinInstance;   // 130
    std::uint8_t unknown138[0x20];            // 138
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");
