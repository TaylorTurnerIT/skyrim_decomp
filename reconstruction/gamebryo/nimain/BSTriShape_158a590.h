// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing and community headers.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// BSTriShape, BSMultiIndexTriShape, NiCloningProcess: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// sub_141330500: CRASHLOGGER_PDB(59818@2026.10.24)
// BSLODMultiIndexTriShape, CopyMembers, lodMode, lodCounts, unknown08, unknown109, unknown160: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

class NiCloningProcess;

class BSTriShape
{
public:
    virtual ~BSTriShape();

    std::uint8_t unknown08[0x100];  // 008
    std::uint8_t lodMode;           // 108
    std::uint8_t unknown109[0x57];  // 109
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSMultiIndexTriShape : public BSTriShape
{
public:
    void CopyMembers(BSMultiIndexTriShape* a_dest, NiCloningProcess& a_cloning);

    std::uint8_t unknown160[0x78];  // 160
};
static_assert(sizeof(BSMultiIndexTriShape) == 0x1D8, "BSMultiIndexTriShape size");

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    void sub_141330500(BSLODMultiIndexTriShape* a_dest, NiCloningProcess& a_cloning);  // compared: 0x158a590

    std::uint32_t lodCounts[3][2];  // 1D8
};
static_assert(offsetof(BSLODMultiIndexTriShape, lodCounts) == 0x1D8, "lodCounts offset");
