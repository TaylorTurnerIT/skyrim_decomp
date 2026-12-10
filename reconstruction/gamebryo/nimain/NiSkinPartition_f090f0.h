// Source exposure: mixed (community headers, symbol tables, and pinned-image analysis).
// Code origin: declarations and layout from community headers and pinned-image analysis; a partial view of NiSkinPartition. The NiRefObject destructor body is adapted from CommonLibSSE-NG.
// Adapted bodies: NiRefObject::~NiRefObject (CharmedBaryon/CommonLibSSE-NG@b93280e src/RE/N/NiRefObject.cpp, MIT).
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// NiSkinPartition, NiSkinPartition::Partition, NiSkinPartition::numPartitions, ::partitions, ::vertexCount, ::unk24, NiObject, NiRefObject, NiRefObject::DeleteThis: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// NiSkinPartition::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// NiSkinPartition::Partition::~Partition: CRASHLOGGER_PDB(59818@2026.10.24) GUESS(low)
// NiRefObject::ms_totalObjects, unk14: GUESS(low)

#pragma once

#include <cstddef>
#include <cstdint>
#include <intrin.h>

// RULE-EXCEPTION: R1, NiRefObject, NiObject and NiSkinPartition here are partial views. This unit defines the NiRefObject destructor body, which
// decrements the live-object count as in CommonLibSSE-NG src/RE/N/NiRefObject.cpp (written with an intrinsic); the shared NiObject.h only declares it.
class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        // Intrinsic: _InterlockedDecrement updates the global NiRefObject live-object count atomically.
        _InterlockedDecrement(&ms_totalObjects);
    }

    virtual void DeleteThis();

    // volatile: _InterlockedDecrement operates on a volatile long global counter.
    static volatile long ms_totalObjects;

    std::uint32_t _refCount{ 0 };  // 08
};
static_assert(sizeof(NiRefObject) == 0x10, "NiRefObject size");

class NiObject : public NiRefObject
{
public:
    ~NiObject() override = default;
};
static_assert(sizeof(NiObject) == 0x10, "NiObject size");

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        ~Partition();

        std::uint8_t data[0x50];  // 00
    };
    static_assert(sizeof(Partition) == 0x50, "Partition size");

    ~NiSkinPartition() override;  // 00

    std::uint32_t numPartitions;  // 10
    std::uint32_t unk14;          // 14
    Partition*    partitions;     // 18
    std::uint32_t vertexCount;    // 20
    std::uint32_t unk24;          // 24
};
static_assert(sizeof(NiSkinPartition) == 0x28, "NiSkinPartition size");
