// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiAdditionalGeometryData, NiObject: EXE_RTTI
// NiAdditionalGeometryData::LoadBinary: CRASHLOGGER_PDB(59818@2026.10.24)
// NiObject::LoadBinary, NiStream, NiBinaryStream, MemoryManager, Allocate: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// iStr, _absoluteCurrentPos, _readFn: CRASHLOGGER_PDB(59818@2026.10.24)
// NiAGDDataStream, NiAGDDataBlock, NiStreamLoadBinary, ReadCallback, ReadValues, ReadBytes, g_memoryManager, g_memoryManagerGuard, InitMemoryManager, numVertices, numStreams, dataStreams, dataBlock, dataBlockSize, data, unknown00, unknown01, unknown02, unknown03, unknown04, unknown08, unknown0C, unknown10, unknown17: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

class MemoryManager
{
public:
    void* Allocate(std::size_t a_size, std::uint32_t a_alignment, bool a_aligned);
};
extern MemoryManager g_memoryManager;
extern std::int32_t  g_memoryManagerGuard;
void InitMemoryManager(MemoryManager* a_manager, std::int32_t* a_guard);

class NiBinaryStream
{
public:
    using ReadCallback = std::uint32_t(NiBinaryStream* a_stream, void* a_buffer, std::uint32_t a_bytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();

    template <class T>
    bool ReadValues(T* a_data, std::uint32_t a_count = 1)
    {
        std::uint32_t size = sizeof(T);
        std::uint32_t toRead = a_count * size;
        std::uint32_t bytesRead = ReadBytes(a_data, toRead, &size);
        return bytesRead == toRead;
    }

    std::uint32_t ReadBytes(void* a_buffer, std::uint32_t a_totalBytes, std::uint32_t* a_componentSizes, std::uint32_t a_numComponents = 1)
    {
        std::uint32_t bytesRead = _readFn(this, a_buffer, a_totalBytes, a_componentSizes, a_numComponents);
        _absoluteCurrentPos += bytesRead;
        return bytesRead;
    }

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
    a_stream.iStr->ReadValues(a_values, a_count);
}

class NiObject
{
public:
    virtual ~NiObject();
    virtual void LoadBinary(NiStream& a_stream);

    std::uint8_t unknown08[0x8];  // 08
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

struct NiAGDDataStream
{
    static void* operator new[](std::size_t a_size)
    {
        if (g_memoryManagerGuard != 2) {
            InitMemoryManager(&g_memoryManager, &g_memoryManagerGuard);
        }
        return g_memoryManager.Allocate(a_size, 0, false);
    }

    NiAGDDataStream()
    {
        unknown01 = 0;
        unknown02 = 0;
        unknown03 = 0;
        unknown04 = 0;
        unknown08 = 0;
        unknown00 = 2;
    }

    void LoadBinary(NiStream& a_stream)
    {
        std::uint32_t value;
        NiStreamLoadBinary(a_stream, &value);
        unknown01 = static_cast<std::uint8_t>(value);
        NiStreamLoadBinary(a_stream, &value);
        unknown02 = static_cast<std::uint8_t>(value);
        NiStreamLoadBinary(a_stream, &unknown04);
        NiStreamLoadBinary(a_stream, &value);
        unknown03 = static_cast<std::uint8_t>(value);
        NiStreamLoadBinary(a_stream, &value);
        NiStreamLoadBinary(a_stream, &unknown08);
        NiStreamLoadBinary(a_stream, &unknown00);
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
    void LoadBinary(NiStream& a_stream, NiAGDDataStream* a_streams, std::uint32_t a_numStreams, std::uint16_t a_numVertices);

    std::uint32_t dataBlockSize;   // 00
    std::uint32_t unknown04;       // 04
    void*         data;            // 08
    std::uint8_t  unknown10[0x8];  // 10
};
static_assert(sizeof(NiAGDDataBlock) == 0x18, "NiAGDDataBlock size");

class NiAdditionalGeometryData : public NiObject
{
public:
    void LoadBinary(NiStream& a_stream) override;  // compared: 0xf1b910

    std::uint32_t    unknown10;    // 10
    std::uint16_t    numVertices;  // 14
    std::uint8_t     numStreams;   // 16
    std::uint8_t     unknown17;    // 17
    NiAGDDataStream* dataStreams;  // 18
    NiAGDDataBlock   dataBlock;    // 20
};
static_assert(sizeof(NiAdditionalGeometryData) == 0x38, "NiAdditionalGeometryData size");
