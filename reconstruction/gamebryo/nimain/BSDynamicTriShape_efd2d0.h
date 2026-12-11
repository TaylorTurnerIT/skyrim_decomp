// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSDynamicTriShape, BSTriShape, NiStream, NiBinaryStream, LoadBinary, dynamicData, dataSize: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// iStr, _absoluteCurrentPos, _readFn: CRASHLOGGER_PDB(59818@2026.10.24)
// NiMalloc, NiFree, ReadCallback, NiStreamLoadBinary, ResizeDynamicData, unknown08, unknown0C, unknown168, unknown174: GUESS(low) STANDIN
#pragma once

#include <cstdint>

void* NiMalloc(std::uint32_t a_size);
void  NiFree(void* a_ptr);

class NiBinaryStream
{
public:
    using ReadCallback = std::uint32_t(NiBinaryStream* a_stream, void* a_buffer, std::uint32_t a_bytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();

    std::uint32_t _absoluteCurrentPos;  // 08
    std::uint32_t unknown0C;            // 0C
    ReadCallback* _readFn;              // 10
};

class NiStream
{
public:
    virtual ~NiStream();

    std::uint8_t    unknown08[0x290];  // 008
    NiBinaryStream* iStr;              // 298
};

template <class T>
inline void NiStreamLoadBinary(NiStream& a_stream, T* a_values, std::uint32_t a_count = 1)
{
    std::uint32_t componentSize = sizeof(T);
    NiBinaryStream* binary = a_stream.iStr;
    binary->_absoluteCurrentPos += binary->_readFn(binary, a_values, sizeof(T) * a_count, &componentSize, 1);
}

class BSTriShape
{
public:
    virtual ~BSTriShape();
    virtual void LoadBinary(NiStream& a_stream);

    std::uint8_t unknown08[0x158];  // 008
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSDynamicTriShape : public BSTriShape
{
public:
    void ResizeDynamicData(std::uint32_t a_size)
    {
        if (a_size != dataSize) {
            NiFree(dynamicData);
            dynamicData = NiMalloc(a_size);
            dataSize = a_size;
        }
    }

    void LoadBinary(NiStream& a_stream) override;  // compared: 0xefd2d0

    void*         dynamicData;       // 160
    std::uint8_t  unknown168[0x8];   // 168
    std::uint32_t dataSize;          // 170
    std::uint8_t  unknown174[0xC];   // 174
};
static_assert(sizeof(BSDynamicTriShape) == 0x180, "BSDynamicTriShape size");
