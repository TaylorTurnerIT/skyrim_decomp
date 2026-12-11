// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSSubIndexTriShape, BSTriShape, NiStream, NiBinaryStream, SaveBinary: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// segmentData, numSegments, oStr, _absoluteCurrentPos, _writeFn: CRASHLOGGER_PDB(59818@2026.10.24)
// SegmentEntry, startIndex, numPrimitives, NiStreamSaveBinary, WriteCallback, WriteValues, WriteBytes, unknown08, unknown0C, unknown10, unknown16C: GUESS(low) STANDIN
#pragma once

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

struct SegmentEntry
{
    std::uint32_t startIndex;     // 00
    std::uint32_t numPrimitives;  // 04
    std::uint8_t  unknown08[12];  // 08
};
static_assert(sizeof(SegmentEntry) == 0x14, "SegmentEntry size");

class BSTriShape
{
public:
    virtual ~BSTriShape();
    virtual void SaveBinary(NiStream& a_stream);

    std::uint8_t unknown08[0x158];  // 008
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSSubIndexTriShape : public BSTriShape
{
public:
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xff6330

    SegmentEntry* segmentData;       // 160
    std::uint32_t numSegments;       // 168
    std::uint8_t  unknown16C[0xC];   // 16C
};
static_assert(sizeof(BSSubIndexTriShape) == 0x178, "BSSubIndexTriShape size");
