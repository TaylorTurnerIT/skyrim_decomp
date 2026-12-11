// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSDynamicTriShape, BSTriShape, NiStream, NiBinaryStream, SaveBinary, dynamicData, dataSize: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// oStr, _absoluteCurrentPos, _writeFn: CRASHLOGGER_PDB(59818@2026.10.24)
// NiStreamSaveBinary, WriteCallback, unknown08, unknown0C, unknown10, unknown168, unknown174: GUESS(low) STANDIN
// Sibling source: momusdigital/fnv_decomp@91e1b6e src/gamebryo2.2/corelibs/nianimation/bsanimnote.cpp:239 resembles NiBinaryStream::BinaryWrite (not opened while drafting; nothing was adapted from it; no-licence)
// Sibling source: momusdigital/f3_decomp@f5bac1b src/f3staging/f3blk_00560000_o2.cpp:14071 resembles NiBinaryStream::BinaryWrite (not opened while drafting; nothing was adapted from it; CC0-1.0)
#pragma once

#include <cstdint>

class NiBinaryStream
{
public:
    using WriteCallback = std::uint32_t(NiBinaryStream* a_stream, const void* a_buffer, std::uint32_t a_bytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();

    template <class T>
    bool Write(const T* a_data, std::uint32_t a_count = 1)
    {
        std::uint32_t size = sizeof(T);
        std::uint32_t toWrite = a_count * size;
        std::uint32_t bytesWritten = BinaryWrite(a_data, toWrite, &size);
        return bytesWritten == toWrite;
    }

    std::uint32_t BinaryWrite(const void* a_buffer, std::uint32_t a_totalBytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents = 1)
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
    a_stream.oStr->Write(a_values, a_count);
}

class BSTriShape
{
public:
    virtual ~BSTriShape();
    virtual void SaveBinary(NiStream& a_stream);

    std::uint8_t unknown08[0x158];  // 008
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSDynamicTriShape : public BSTriShape
{
public:
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xefd3c0

    void*         dynamicData;       // 160
    std::uint8_t  unknown168[0x8];   // 168
    std::uint32_t dataSize;          // 170
    std::uint8_t  unknown174[0xC];   // 174
};
static_assert(sizeof(BSDynamicTriShape) == 0x180, "BSDynamicTriShape size");
