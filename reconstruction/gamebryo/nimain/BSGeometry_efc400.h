// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSGeometry, BSGeometry::~BSGeometry, BSGeometry::GetRTTI, BSGeometry::AsGeometry, BSGeometry::LoadBinary, BSGeometry::LinkObject, BSGeometry::RegisterStreamables, BSGeometry::SaveBinary, BSGeometry::IsEqual, BSGeometry::ProcessClone, BSGeometry::PostLinkObject, BSGeometry::AttachProperty, BSGeometry::SetSelectiveUpdateFlags, BSGeometry::UpdateDownwardPass, BSGeometry::UpdateSelectedDownwardPass, BSGeometry::UpdateRigidDownwardPass, BSGeometry::UpdateWorldBound, BSGeometry::OnVisible, BSGeometry::AsMultiIndexTriShape, BSGeometry::AsSkinnedDecalTriShape, BSGeometry::Unk_37, NiBinaryStream, NiStream, NiStream::SaveLinkID, NiStream::oStr, NiStream::Unk_07, NiBound, NiProperty, NiSkinInstance, modelBound, skinInstance, vertexDesc: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// alphaProperty, shaderProperty: CRASHLOGGER_PDB(59818@2026.10.24)
// BSMultiIndexTriShape, BSSkinnedDecalTriShape, NiBinaryStream, NiStream, NiBound, NiProperty, NiSkinInstance: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// absoluteCurrentPos, writeFn, vptr, readFn, Unk_00, Unk_01, Unk_02, Unk_03, Unk_04, Unk_05, Unk_06, Unk_08, Unk_09, Unk_0A, Unk_0B, unknown00, unknown08, unknown0C, unknown138, unknown150: GUESS(low)
#pragma once

#include <cstdint>
#include "declarations/NiAVObject.h"

class BSMultiIndexTriShape;
class BSSkinnedDecalTriShape;
class NiProperty;
class NiSkinInstance;

class NiBinaryStream
{
public:
    void* vptr;                               // 00
    std::uint32_t absoluteCurrentPos;         // 08
    std::uint32_t unknown0C;                  // 0C
    void* readFn;                             // 10
    std::uint32_t (*writeFn)(NiBinaryStream*, const void*, std::uint32_t, std::uint32_t*, std::uint32_t);  // 18
};

class NiStream
{
public:
    virtual void Unk_00();                    // 00
    virtual void Unk_01();                    // 01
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
    virtual void SaveLinkID(const NiObject* a_object);  // 0C

    std::uint8_t unknown08[0x298];            // 08
    NiBinaryStream* oStr;                     // 2A0
};

class NiBound
{
public:
    void SaveBinary(NiStream& a_stream);

    std::uint8_t unknown00[0x10];             // 00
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
    virtual void SaveBinary(NiStream& a_stream);  // compared: 0xefc400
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

    NiBound modelBound;                       // 110
    NiObject* alphaProperty;                  // 120
    NiObject* shaderProperty;                 // 128
    NiObject* skinInstance;                   // 130
    std::uint8_t unknown138[0x10];            // 138
    std::uint64_t vertexDesc;                 // 148
    std::uint8_t unknown150[0x8];             // 150
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");
