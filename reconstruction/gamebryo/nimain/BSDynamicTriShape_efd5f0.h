// Source exposure: mixed (community declarations; CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Code origin: original reconstruction from pinned-image observations and community headers.
// BSDynamicTriShape, BSTriShape, BSSpinLock, dynamicData, lock, dataSize, frameCount, type: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// BSDynamicTriShape::BSDynamicTriShape, BSTriShape::BSTriShape: CRASHLOGGER_PDB(59818@2026.10.24)
// owningThread, lockCount, unknown08, unknown151, unknown178, unknown17C: GUESS(low)
#pragma once

#include <cstdint>

struct BSSpinLock
{
    BSSpinLock() :
        owningThread(0),
        lockCount(0)
    {}

    std::uint32_t owningThread;  // 00
    std::uint32_t lockCount;     // 04
};

class BSTriShape
{
public:
    BSTriShape();
    virtual ~BSTriShape();

    std::uint8_t unknown08[0x148];  // 008
    std::uint8_t type;              // 150
    std::uint8_t unknown151[0xF];   // 151
};
static_assert(sizeof(BSTriShape) == 0x160, "BSTriShape size");

class BSDynamicTriShape : public BSTriShape
{
public:
    BSDynamicTriShape();  // compared: 0xefd5f0

    void*         dynamicData;  // 160
    BSSpinLock    lock;         // 168
    std::uint32_t dataSize;     // 170
    std::uint32_t frameCount;   // 174
    std::uint32_t unknown178;   // 178
    std::uint32_t unknown17C;   // 17C
};
static_assert(sizeof(BSDynamicTriShape) == 0x180, "BSDynamicTriShape size");
