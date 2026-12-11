// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from pinned-image observations and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Base form: shared header declarations/NiObject.h for NiObject.
// NiGeometryData, NiGeometryData::~NiGeometryData, NiGeometryData::GetRTTI, NiGeometryData::LoadBinary, NiGeometryData::LinkObject, NiGeometryData::RegisterStreamables, NiGeometryData::SaveBinary, NiGeometryData::IsEqual, NiGeometryData::SetActiveVertexCount, NiGeometryData::GetActiveVertexCount, NiGeometryData::AsTriStripsData, NiGeometryData::AsTriShapeData, NiGeometryData::Unk_29, NiStream, NiStream::Load1, NiStream::Load2, NiStream::Load3, NiStream::Save1, NiStream::Save2, NiStream::Save3, NiStream::Unk_07, NiStream::RegisterFixedString, NiStream::RegisterSaveObject, NiStream::ChangeObject, NiStream::GetLinkIDFromObject, NiStream::SaveLinkID, NiBinaryStream, NiPoint2, NiPoint3, NiColorA, NiBound, NiAdditionalGeometryData, BSFixedString, vertices, id, dirtyFlags, dataFlags, bound, vertex, normal, color, texture, additionalGeomData, keepFlags, compressFlags, unk50, unk62: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// oStr, _absoluteCurrentPos, _writeFn: CRASHLOGGER_PDB(59818@2026.10.24)
// NiTriStripsData, NiTriShapeData: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// WriteCallback, WriteValues, WriteBytes, NiStreamSaveBinary, SaveColors, kNormalBinormalTangentMask, kTextureSetMask, kConsistencyMask, unknown08, unknown0C, unknown10, unknown48, unknown54, unknown63: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>
#include "declarations/NiObject.h"

class BSFixedString;
class NiTriStripsData;
class NiTriShapeData;
struct NiColorA;

class NiAdditionalGeometryData : public NiObject
{
};

class NiBinaryStream
{
public:
    using WriteCallback = std::uint32_t(NiBinaryStream* a_stream, const void* a_buffer, std::uint32_t a_bytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();

    template <class T>
    bool WriteValues(const T* a_data, std::uint32_t a_count = 1)
    {
        std::uint32_t size = sizeof(T);
        std::uint32_t toWrite = a_count * size;
        std::uint32_t bytesWritten = WriteBytes(a_data, toWrite, &size);
        return bytesWritten == toWrite;
    }

    std::uint32_t WriteBytes(const void* a_buffer, std::uint32_t a_totalBytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents = 1)
    {
        std::uint32_t bytesWritten = _writeFn(this, a_buffer, a_totalBytes, a_componentSizes, a_numComponents);
        _absoluteCurrentPos += bytesWritten;
        return bytesWritten;
    }

    std::uint32_t  _absoluteCurrentPos;  // 08
    std::uint32_t  unknown0C;            // 0C
    void*          unknown10;            // 10
    WriteCallback* _writeFn;             // 18
};

class NiStream
{
public:
    virtual ~NiStream();                                                       // 00
    virtual bool          Load1(NiBinaryStream* a_stream);                     // 01
    virtual bool          Load2(char* a_buffer, std::uint64_t a_len);          // 02
    virtual bool          Load3(const char* a_path);                           // 03
    virtual bool          Save1(NiBinaryStream* a_stream);                     // 04
    virtual bool          Save2(char*& a_path, std::uint64_t& a_len);          // 05
    virtual bool          Save3(const char* a_path);                           // 06
    virtual void          Unk_07();                                            // 07
    virtual bool          RegisterFixedString(const BSFixedString& a_string);  // 08
    virtual bool          RegisterSaveObject(NiObject* a_object);              // 09
    virtual bool          ChangeObject(NiObject* a_object);                    // 0A
    virtual std::uint32_t GetLinkIDFromObject(const NiObject* a_object);       // 0B
    virtual void          SaveLinkID(const NiObject* a_object);                // 0C

    std::uint8_t    unknown08[0x298];  // 008
    NiBinaryStream* oStr;              // 2A0
};

template <class T>
inline void NiStreamSaveBinary(NiStream& a_stream, const T& a_value)
{
    a_stream.oStr->WriteValues(&a_value, 1);
}

template <class T>
inline void NiStreamSaveBinary(NiStream& a_stream, const T* a_values, std::uint32_t a_count)
{
    a_stream.oStr->WriteValues(a_values, a_count);
}

void SaveColors(NiStream& a_stream, const NiColorA* a_colors, std::uint32_t a_count);

struct NiPoint2
{
    static void SaveBinary(NiStream& a_stream, const NiPoint2* a_points, std::uint32_t a_count)
    {
        std::uint32_t size = sizeof(float);
        a_stream.oStr->WriteBytes(a_points, a_count * sizeof(NiPoint2), &size);
    }

    float x;  // 00
    float y;  // 04
};
static_assert(sizeof(NiPoint2) == 0x8, "NiPoint2 size");

struct NiPoint3
{
    static void SaveBinary(NiStream& a_stream, const NiPoint3* a_points, std::uint32_t a_count)
    {
        std::uint32_t size = sizeof(float);
        a_stream.oStr->WriteBytes(a_points, a_count * sizeof(NiPoint3), &size);
    }

    float x;  // 00
    float y;  // 04
    float z;  // 08
};
static_assert(sizeof(NiPoint3) == 0xC, "NiPoint3 size");

struct NiBound
{
    void SaveBinary(NiStream& a_stream);

    NiPoint3 center;  // 00
    float    radius;  // 0C
};
static_assert(sizeof(NiBound) == 0x10, "NiBound size");

class NiGeometryData : public NiObject
{
public:
    static constexpr std::uint16_t kNormalBinormalTangentMask = 0xF000;
    static constexpr std::uint16_t kTextureSetMask = 0x0001;
    static constexpr std::uint16_t kConsistencyMask = 0x7000;

    ~NiGeometryData() override;  // 00
    const NiRTTI* GetRTTI() const override;  // 02
    void LoadBinary(NiStream& a_stream) override;  // 18
    void LinkObject(NiStream& a_stream) override;  // 19
    bool RegisterStreamables(NiStream& a_stream) override;  // 1A
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xefa1d0  // slot 1B
    bool IsEqual(NiObject* a_object) override;  // 1C
    virtual void SetActiveVertexCount(std::uint16_t a_count);  // 25
    virtual std::uint16_t GetActiveVertexCount() const;  // 26
    virtual NiTriStripsData* AsTriStripsData();  // 27
    virtual NiTriShapeData* AsTriShapeData();  // 28
    virtual void Unk_29(void) = 0;  // 29

    std::uint16_t             vertices;            // 10
    std::uint16_t             id;                  // 12
    std::uint16_t             dirtyFlags;          // 14
    std::uint16_t             dataFlags;           // 16
    NiBound                   bound;               // 18
    NiPoint3*                 vertex;              // 28
    NiPoint3*                 normal;              // 30
    NiColorA*                 color;               // 38
    NiPoint2*                 texture;             // 40
    std::uint8_t              unknown48[0x8];      // 48
    std::uint32_t             unk50;               // 50
    std::uint32_t             unknown54;           // 54
    NiAdditionalGeometryData* additionalGeomData;  // 58
    std::uint8_t              keepFlags;           // 60
    std::uint8_t              compressFlags;       // 61
    std::uint8_t              unk62;               // 62
    std::uint8_t              unknown63[0x5];      // 63
};
static_assert(sizeof(NiGeometryData) == 0x68, "NiGeometryData size");
