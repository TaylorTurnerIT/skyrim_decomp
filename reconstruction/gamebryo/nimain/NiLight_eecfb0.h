// Source exposure: mixed (community declarations; CrashLogger PDB names; sibling FNV decompilation; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// NiLight, NiAVObject, NiColor, NiStream, NiBinaryStream, ambient, diffuse, radius, fade, SaveBinary, WriteFn, oStr, unk138: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiLight::SaveBinary: CRASHLOGGER_PDB(59818@2026.10.24)
// Write: SIBLING(momusdigital/fnv_decomp@2b07cb3e, CC0-1.0)
// absoluteCurrentPos, unk0C, unk10, writeFn, unk00, unk13C: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class NiStream;

class NiBinaryStream
{
public:
    using WriteFn = std::uint32_t(NiBinaryStream* a_this, const void* a_buffer, std::uint32_t a_bytes,
        std::uint32_t* a_componentSizes, std::uint32_t a_numComponents);

    virtual ~NiBinaryStream();

    template <class T>
    void Write(const T* a_value, std::uint32_t a_count = 1)
    {
        std::uint32_t size = sizeof(T);
        absoluteCurrentPos += writeFn(this, a_value, sizeof(T) * a_count, &size, 1);
    }

    std::uint32_t absoluteCurrentPos;  // 08
    std::uint32_t unk0C;               // 0C
    void*         unk10;               // 10
    WriteFn*      writeFn;             // 18
};
static_assert(sizeof(NiBinaryStream) == 0x20, "NiBinaryStream size");

class NiStream
{
public:
    std::uint8_t    unk00[0x2A0];  // 00
    NiBinaryStream* oStr;          // 2A0
};
static_assert(offsetof(NiStream, oStr) == 0x2A0, "oStr offset");

class NiColor
{
public:
    void SaveBinary(NiStream& a_stream);

    float red;    // 00
    float green;  // 04
    float blue;   // 08
};
static_assert(sizeof(NiColor) == 0x0C, "NiColor size");

class NiAVObject
{
public:
    void SaveBinary(NiStream& a_stream);

    std::uint8_t unk00[0x110];  // 00
};
static_assert(sizeof(NiAVObject) == 0x110, "NiAVObject size");

class NiLight : public NiAVObject
{
public:
    void SaveBinary(NiStream& a_stream);  // compared: 0xeecfb0

    NiColor       ambient;  // 110
    NiColor       diffuse;  // 11C
    NiColor       radius;   // 128
    float         fade;     // 134
    std::uint32_t unk138;   // 138
    std::uint32_t unk13C;   // 13C
};
static_assert(offsetof(NiLight, ambient) == 0x110, "ambient offset");
static_assert(offsetof(NiLight, diffuse) == 0x11C, "diffuse offset");
static_assert(offsetof(NiLight, radius) == 0x128, "radius offset");
static_assert(offsetof(NiLight, fade) == 0x134, "fade offset");
static_assert(sizeof(NiLight) == 0x140, "NiLight size");
