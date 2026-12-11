// Source exposure: mixed (CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// QueuedActor, QueuedActor::QueuedActor: CRASHLOGGER_PDB(59818@2026.10.24)
#pragma once

#include "bssystem/QueuedReference.h"

class QueuedActor : public QueuedReference
{
public:
    QueuedActor(BSPointerHandle<TESObjectREFR> a_ref, std::uint32_t a_priority);
    ~QueuedActor() override;
};
