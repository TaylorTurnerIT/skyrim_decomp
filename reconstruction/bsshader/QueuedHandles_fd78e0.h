// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// SPDX-License-Identifier: CC0-1.0
// Code origin: original reconstruction from pinned-image observations.
// QueuedFile, QueuedHandles, QueuedHandles::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// SecondaryHandleBase, QueuedHandleList, unknown08, unknown00, handleList: GUESS(low)
#pragma once

#include <cstddef>
#include <cstdint>

class QueuedFile
{
public:
    virtual ~QueuedFile();

    std::uint8_t unknown08[0x30];  // 08
};
static_assert(sizeof(QueuedFile) == 0x38, "QueuedFile size");

class SecondaryHandleBase
{
public:
    virtual ~SecondaryHandleBase();

    std::uint8_t unknown08[0x18];  // 08
};
static_assert(sizeof(SecondaryHandleBase) == 0x20, "SecondaryHandleBase size");

struct QueuedHandleList
{
    ~QueuedHandleList();

    std::uint8_t unknown00[0x30];  // 00
};
static_assert(sizeof(QueuedHandleList) == 0x30, "QueuedHandleList size");

class QueuedHandles : public QueuedFile, public SecondaryHandleBase
{
public:
    ~QueuedHandles() override;

    QueuedHandleList handleList;  // 58
};
static_assert(offsetof(QueuedHandles, handleList) == 0x58, "QueuedHandles::handleList offset");
static_assert(sizeof(QueuedHandles) == 0x88, "QueuedHandles size");
