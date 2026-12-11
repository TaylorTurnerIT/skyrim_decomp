// Source exposure: mixed (CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing. Declarations only; no function of this header is compared here.
// SPDX-License-Identifier: CC0-1.0
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// QueuedModel, QueuedModel::~QueuedModel: CRASHLOGGER_PDB(59818@2026.10.24)
// TESQueuedHandles: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// TESModelDB: SYMBOLS(tesv-2013-map); identification at this address is inferred
// QueuedModel::QueuedModel, QueuedHandlesPrimaryBase, QueuedHandlesSecondaryBase, BSQueuedHandles, unk08, unk40, unk80, unk84, unk88, unk8C: GUESS(low) STANDIN
#pragma once

#include <cstddef>
#include <cstdint>

void operator delete(void* a_ptr, std::size_t a_size) noexcept;

class QueuedHandlesPrimaryBase
{
public:
    virtual ~QueuedHandlesPrimaryBase();  // 00

    std::uint64_t unk08[6];  // 08
};
static_assert(sizeof(QueuedHandlesPrimaryBase) == 0x38, "QueuedHandlesPrimaryBase size");

class QueuedHandlesSecondaryBase
{
public:
    virtual ~QueuedHandlesSecondaryBase();  // 00
};

// Partial view: the members after the secondary base are only partly known.
class BSQueuedHandles : public QueuedHandlesPrimaryBase, public QueuedHandlesSecondaryBase
{
public:
    ~BSQueuedHandles() override;

    std::uint8_t  unk40[0x40];  // 40
    std::uint32_t unk80;        // 80
    std::uint32_t unk84;        // 84
    std::uint32_t unk88;        // 88
    std::uint32_t unk8C;        // 8C
};
static_assert(sizeof(BSQueuedHandles) == 0x90, "BSQueuedHandles size");

namespace TESModelDB
{
    class TESQueuedHandles : public BSQueuedHandles
    {
    public:
        ~TESQueuedHandles() override {}
    };
}

class QueuedModel : public TESModelDB::TESQueuedHandles
{
public:
    explicit QueuedModel(std::uint32_t a_priority);
    ~QueuedModel() override = default;
};
static_assert(sizeof(QueuedModel) == 0x90, "QueuedModel size");
