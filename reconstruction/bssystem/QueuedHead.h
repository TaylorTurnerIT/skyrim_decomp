// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// QueuedHead, QueuedHead::QueuedHead: CRASHLOGGER_PDB(59818@2026.10.24)
// ref, unk3C, unk40, unk48: GUESS(low)
#pragma once

#include "bssystem/QueuedReference.h"

class QueuedHead : public QueuedFile
{
public:
    QueuedHead(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority, QueuedFile* a_parent);
    ~QueuedHead() override;

    BSPointerHandle<TESObjectREFR> ref;    // 38
    std::uint32_t                  unk3C;  // 3C
    void*                          unk40;  // 40
    void*                          unk48;  // 48
};
static_assert(offsetof(QueuedHead, ref) == 0x38, "QueuedHead::ref offset");
static_assert(offsetof(QueuedHead, unk40) == 0x40, "QueuedHead::unk40 offset");
static_assert(offsetof(QueuedHead, unk48) == 0x48, "QueuedHead::unk48 offset");
