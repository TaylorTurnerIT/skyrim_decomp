// Source exposure: mixed (symbol files; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: CC0-1.0
// 0xfc2770 BSTaskThread::~BSTaskThread
// CI hash: 0xfc2770 ??1BSTaskThread@@UEAA@XZ
// 0xfc47b0 BSTaskThread::dtor_deleting
// CI hash: 0xfc47b0 ??_GBSTaskThread@@UEAAPEAXI@Z
// Adapted bodies: none
#include "BSTaskThread.h"

BSTaskThread::~BSTaskThread()
{
    CloseHandle(taskEvent);
    CloseHandle(pauseSemaphore);
}
