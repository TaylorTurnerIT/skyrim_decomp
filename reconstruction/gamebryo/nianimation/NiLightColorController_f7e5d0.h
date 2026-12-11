// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiLightColorController, NiLightColorController::LoadBinary: CRASHLOGGER_PDB(59818@2026.10.24)
// NiBinaryStream, NiStream, NiPoint3InterpController: STANDIN EXE_RTTI
// ReadFn, iStr: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// Read, flags: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// absoluteCurrentPos, unk0C, readFn, unk00: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiBinaryStream
{
public:
    using ReadFn = std::uint32_t(NiBinaryStream* a_this, void* a_buffer, std::uint32_t a_bytes,
        std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();

    template <class T>
    void Read(T* a_value, std::uint32_t a_count = 1)
    {
        std::uint32_t size = sizeof(T);
        absoluteCurrentPos += readFn(this, a_value, sizeof(T) * a_count, &size, 1);
    }

    std::uint32_t absoluteCurrentPos;  // 08
    std::uint32_t unk0C;               // 0C
    ReadFn*       readFn;              // 10
};
static_assert(sizeof(NiBinaryStream) == 0x18, "NiBinaryStream size");

class NiStream
{
public:
    std::uint8_t    unk00[0x298];  // 00
    NiBinaryStream* iStr;          // 298
};
static_assert(offsetof(NiStream, iStr) == 0x298, "iStr offset");

class NiPoint3InterpController
{
public:
    void LoadBinary(NiStream& a_stream);

    std::uint8_t unk00[0x50];  // 00
};
static_assert(sizeof(NiPoint3InterpController) == 0x50, "NiPoint3InterpController size");

class NiLightColorController : public NiPoint3InterpController
{
public:
    void LoadBinary(NiStream& a_stream);  // compared: 0xf7e5d0

    std::uint16_t flags;  // 50
};
static_assert(offsetof(NiLightColorController, flags) == 0x50, "flags offset");
