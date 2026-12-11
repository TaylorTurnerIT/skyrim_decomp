// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiAdditionalGeometryData, NiObject: EXE_RTTI
// NiAdditionalGeometryData::SaveBinary: CRASHLOGGER_PDB(59818@2026.10.24)
// NiObject::SaveBinary, NiStream, NiBinaryStream: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// oStr, _absoluteCurrentPos, _writeFn: CRASHLOGGER_PDB(59818@2026.10.24)
// NiAGDDataStream, NiAGDDataBlock, NiStreamSaveBinary, WriteCallback, WriteValues, WriteBytes, numVertices, numStreams, dataStreams, dataBlock, dataBlockSize, data, unknown00, unknown01, unknown02, unknown03, unknown04, unknown08, unknown0C, unknown10, unknown17: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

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
    virtual ~NiStream();

    std::uint8_t    unknown08[0x298];  // 008
    NiBinaryStream* oStr;              // 2A0
};

template <class T>
inline void NiStreamSaveBinary(NiStream& a_stream, const T* a_values, std::uint32_t a_count = 1)
{
    a_stream.oStr->WriteValues(a_values, a_count);
}

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& a_stream);

    std::uint8_t unknown08[0x8];  // 08
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

struct NiAGDDataStream
{
    void SaveBinary(NiStream& a_stream) const
    {
        std::uint32_t value = unknown01;
        NiStreamSaveBinary(a_stream, &value);
        value = unknown02;
        NiStreamSaveBinary(a_stream, &value);
        NiStreamSaveBinary(a_stream, &unknown04);
        value = unknown03;
        NiStreamSaveBinary(a_stream, &value);
        value = 0;
        NiStreamSaveBinary(a_stream, &value);
        NiStreamSaveBinary(a_stream, &unknown08);
        NiStreamSaveBinary(a_stream, &unknown00);
    }

    std::uint8_t  unknown00;  // 00
    std::uint8_t  unknown01;  // 01
    std::uint8_t  unknown02;  // 02
    std::uint8_t  unknown03;  // 03
    std::uint32_t unknown04;  // 04
    std::uint32_t unknown08;  // 08
};
static_assert(sizeof(NiAGDDataStream) == 0xC, "NiAGDDataStream size");

struct NiAGDDataBlock
{
    void SaveBinary(NiStream& a_stream, NiAGDDataStream* a_streams, std::uint32_t a_numStreams, std::uint16_t a_numVertices);

    std::uint32_t dataBlockSize;   // 00
    std::uint32_t unknown04;       // 04
    void*         data;            // 08
    std::uint8_t  unknown10[0x8];  // 10
};
static_assert(sizeof(NiAGDDataBlock) == 0x18, "NiAGDDataBlock size");

class NiAdditionalGeometryData : public NiObject
{
public:
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xf1bc80

    std::uint32_t    unknown10;    // 10
    std::uint16_t    numVertices;  // 14
    std::uint8_t     numStreams;   // 16
    std::uint8_t     unknown17;    // 17
    NiAGDDataStream* dataStreams;  // 18
    NiAGDDataBlock   dataBlock;    // 20
};
static_assert(sizeof(NiAdditionalGeometryData) == 0x38, "NiAdditionalGeometryData size");
