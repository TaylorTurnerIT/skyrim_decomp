// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing; the class layout follows the
// accepted NiPSysDragFieldModifier_fab960 unit and the stream helpers the accepted units use.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiPSysDragFieldModifier, SaveBinary, NiPSysFieldModifier: CRASHLOGGER_PDB(59818@2026.10.24)
// useDirection, directionX, directionY, directionZ: GUESS(low); the flag and vector the saver writes
// NiBinaryStream, NiStream, binary_write, oStr: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// writeFn, absoluteCurrentPos, unk0C, unk00: GUESS(low); stand-in member names
// Adapted bodies: NiBinaryStream::binary_write follows CharmedBaryon/CommonLibSSE-NG@b93280e include/RE/N/NiBinaryStream.h and src/RE/N/NiBinaryStream.cpp (MIT); written from that logic.
#pragma once

#include <cstddef>
#include <cstdint>

class NiBinaryStream
{
public:
    using WriteFn = std::uint32_t(NiBinaryStream* a_this, const void* a_buffer, std::uint32_t a_bytes,
                                  std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();

    std::uint32_t binary_write(const void* a_buffer, std::uint32_t a_totalBytes, std::uint32_t* a_componentSizes,
                               std::uint32_t a_numComponents = 1)
    {
        std::uint32_t bytesWritten = writeFn(this, a_buffer, a_totalBytes, a_componentSizes, a_numComponents);
        absoluteCurrentPos += bytesWritten;
        return bytesWritten;
    }

    std::uint32_t absoluteCurrentPos;  // 08
    std::uint32_t unk0C;               // 0C
    void*         readFn;              // 10
    WriteFn*      writeFn;             // 18
};

class NiStream
{
public:
    std::uint8_t    unk00[0x298];  // 00
    NiBinaryStream* iStr;          // 298
    NiBinaryStream* oStr;          // 2A0
};
static_assert(offsetof(NiStream, oStr) == 0x2A0, "output stream pointer offset");

class NiObject
{
public:
    virtual ~NiObject();
};

class NiPSysFieldModifier : public NiObject
{
public:
    virtual void SaveBinary(NiStream& a_stream);

    std::uint8_t unk08[0x48];  // 08
};
static_assert(sizeof(NiPSysFieldModifier) == 0x50, "NiPSysFieldModifier size");

class NiPSysDragFieldModifier : public NiPSysFieldModifier
{
public:
    void SaveBinary(NiStream& a_stream) override;  // compared: 0xfab8e0

    bool  useDirection;  // 50
    float directionX;    // 54
    float directionY;    // 58
    float directionZ;    // 5C
};
static_assert(sizeof(NiPSysDragFieldModifier) == 0x60, "NiPSysDragFieldModifier size");

void SaveTriple(const float* a_source, NiStream& a_stream);  // 0xedc070
