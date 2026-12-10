// Source exposure: mixed (community headers, symbol tables, sibling source, and pinned-image analysis).
// Code origin: declarations and layout from community headers and pinned-image analysis; NiPoint3::operator= adapted from the cited sibling; one shared view of the value types that the skin units use.
// Adapted bodies: NiPoint3::operator= (momusdigital/f3_decomp@f5bac1b5, CC0-1.0; Sibling source below).
// Sibling source: momusdigital/f3_decomp@f5bac1b5 src/f3staging/f3blk_008e0000_o2.cpp:22380
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiTransform, NiMatrix3, NiPoint3, NiBound: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiPoint3::ZERO, NiPoint3::operator=: SIBLING(momusdigital/f3_decomp@f5bac1b5, CC0-1.0)
// f3_decomp@f5bac1b5 is a permitted sibling (AGENTS.md, Keep private inputs private).
// x, y, z, entry, rotate, translate, scale, center, radius: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiBound::ComputeFromData: SYMBOLS(tesv-2013-map) SYMBOLS(fo4-pdb)
// kIdentityMatrix, MakeIdentity, CopyFrom, LoadBound, SaveBound, SaveBinary: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

#include "bscore/MemoryManager.h"

class NiStream;

class NiPoint3
{
public:
    static const NiPoint3 ZERO;

    NiPoint3() : x(0.0f), y(0.0f), z(0.0f) {}

    static void* operator new[](std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    void CopyFrom(const NiPoint3& a_src) noexcept
    {
        x = a_src.x;
        y = a_src.y;
        z = a_src.z;
    }

    NiPoint3& operator=(const NiPoint3& a_other)
    {
        CopyFrom(a_other);
        return *this;
    }

    float x;  // 00
    float y;  // 04
    float z;  // 08
};
static_assert(sizeof(NiPoint3) == 0x0C, "NiPoint3 size");

class NiMatrix3
{
public:
    static const NiMatrix3 kIdentityMatrix;

    float entry[3][3];  // 00
};
static_assert(sizeof(NiMatrix3) == 0x24, "NiMatrix3 size");

class NiTransform
{
public:
    NiTransform() : translate() {}

    void MakeIdentity();
    NiTransform operator*(const NiTransform& a_rhs) const;
    void SaveBinary(NiStream& a_stream);

    NiMatrix3 rotate;     // 00
    NiPoint3  translate;  // 24
    float     scale;      // 30
};
static_assert(sizeof(NiTransform) == 0x34, "NiTransform size");

class NiBound
{
public:
    void LoadBound(NiStream& a_stream);
    void SaveBound(NiStream& a_stream);
    void SaveBinary(NiStream& a_stream);
    void ComputeFromData(std::int32_t a_count, const NiPoint3* a_data);

    NiPoint3 center;  // 00
    float    radius;  // 0C
};
static_assert(sizeof(NiBound) == 0x10, "NiBound size");
