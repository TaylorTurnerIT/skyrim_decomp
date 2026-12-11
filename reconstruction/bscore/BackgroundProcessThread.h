// Source exposure: mixed (CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// BackgroundProcessThread, BackgroundProcessThread::~BackgroundProcessThread, BackgroundProcessThread::dtor_deleting: CRASHLOGGER_PDB(59818@2026.10.24)
// SubObject, unk68, unk70: GUESS(low) STANDIN
#pragma once

#include "bscore/BSTaskThread.h"

// Owned object with a virtual destructor.
class SubObject
{
public:
    virtual ~SubObject();  // 00
};

class BackgroundProcessThread : public BSTaskThread
{
public:
    ~BackgroundProcessThread() override;

    std::uint32_t unk68;  // 68
    SubObject*    unk70;  // 70
};
static_assert(sizeof(BackgroundProcessThread) == 0x78, "BackgroundProcessThread size");
static_assert(offsetof(BackgroundProcessThread, unk70) == 0x70, "BackgroundProcessThread::unk70 offset");
