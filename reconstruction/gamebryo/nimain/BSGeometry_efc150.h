// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSGeometry, BSGeometry::~BSGeometry, BSGeometry::GetRTTI, BSGeometry::AsGeometry, BSGeometry::LoadBinary, BSGeometry::LinkObject, BSGeometry::RegisterStreamables, BSGeometry::SaveBinary, BSGeometry::IsEqual, BSGeometry::ProcessClone, BSGeometry::PostLinkObject, BSGeometry::AttachProperty, BSGeometry::SetSelectiveUpdateFlags, BSGeometry::UpdateDownwardPass, BSGeometry::UpdateSelectedDownwardPass, BSGeometry::UpdateRigidDownwardPass, BSGeometry::UpdateWorldBound, BSGeometry::OnVisible, BSGeometry::AsMultiIndexTriShape, BSGeometry::AsSkinnedDecalTriShape, BSGeometry::Unk_37, NiBinaryStream, NiStream, NiStream::iStr, NiPoint3, NiBound, modelBound, center, radius, vertexDesc: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiStream::AddLinkID: CRASHLOGGER_PDB(59818@2026.10.24)
// BSMultiIndexTriShape, BSSkinnedDecalTriShape, NiBinaryStream, NiStream, NiPoint3, NiBound: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// absoluteCurrentPos, readFn, vptr, g_zeroPoint, LoadBinaryFields, ResetBound, unknown00, unknown0C, unknown120, unknown150: GUESS(low)
#pragma once

#include <cstdint>
#include "declarations/NiAVObject.h"

class BSMultiIndexTriShape;
class BSSkinnedDecalTriShape;

struct NiPoint3
{
    float x;                                  // 00
    float y;                                  // 04
    float z;                                  // 08
};

extern const NiPoint3 g_zeroPoint;

class NiBinaryStream
{
public:
    void* vptr;                               // 00
    std::uint32_t absoluteCurrentPos;         // 08
    std::uint32_t unknown0C;                  // 0C
    std::uint32_t (*readFn)(NiBinaryStream*, void*, std::uint32_t, std::uint32_t*, std::uint32_t);  // 10
};

class NiStream
{
public:
    void AddLinkID();

    std::uint8_t unknown00[0x298];            // 00
    NiBinaryStream* iStr;                     // 298
};

class NiBound
{
public:
    void LoadBinaryFields(NiStream& a_stream);

    void ResetBound(const NiPoint3& a_center, float a_radius)
    {
        center.x = a_center.x;
        center.y = a_center.y;
        center.z = a_center.z;
        radius = a_radius;
    }

    NiPoint3 center;                          // 00
    float radius;                             // 0C
};

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();                    // 00
    virtual const NiRTTI* GetRTTI() const;    // 02
    virtual BSGeometry* AsGeometry();         // 07
    virtual void LoadBinary(NiStream& a_stream);  // compared: 0xefc150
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

    NiBound modelBound;                       // 110
    std::uint8_t unknown120[0x28];            // 120
    std::uint64_t vertexDesc;                 // 148
    std::uint8_t unknown150[0x8];             // 150
};
static_assert(sizeof(BSGeometry) == 0x158, "BSGeometry size");
