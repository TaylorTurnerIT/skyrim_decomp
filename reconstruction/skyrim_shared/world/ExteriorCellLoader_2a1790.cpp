// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: none
// 0x2a1790 ExteriorCellLoader::~ExteriorCellLoader
// CI hash: 0x2a1790 ??1ExteriorCellLoader@@QEAA@XZ
// 0x2a18f0 ExteriorCellLoader::Release
// CI hash: 0x2a18f0 ?Release@ExteriorCellLoader@@SAXXZ
// 0x2a25e0 ExteriorCellLoader::Function2a25e0
// CI hash: 0x2a25e0 ?Function2a25e0@ExteriorCellLoader@@QEAAXFF@Z
// 0x2a2680 ExteriorCellLoader::Function2a2680
// CI hash: 0x2a2680 ?Function2a2680@ExteriorCellLoader@@QEAAXI@Z
// 0x2a26f0 ExteriorCellLoader::QueuedCellCount
// CI hash: 0x2a26f0 ?QueuedCellCount@ExteriorCellLoader@@QEBAIXZ
// 0x2a2700 ExteriorCellLoader::FinishLoadingAllQueuedCells
// CI hash: 0x2a2700 ?FinishLoadingAllQueuedCells@ExteriorCellLoader@@QEAAXXZ
// 0x2a2740 ExteriorCellLoader::LoadCellData
// CI hash: 0x2a2740 ?LoadCellData@ExteriorCellLoader@@QEAAXAEAUEXTERIOR_CELL_DATA@@@Z
// 0x2a2890 ExteriorCellLoader::AttachLoadedCell
// CI hash: 0x2a2890 ?AttachLoadedCell@ExteriorCellLoader@@QEAAXPEAVTESObjectCELL@@@Z
#include "ExteriorCellLoader_2a1790.h"

ExteriorCellLoader::~ExteriorCellLoader()
{
    ClearData();
}

void ExteriorCellLoader::Release()
{
    if (g_exteriorCellLoader) {
        delete g_exteriorCellLoader;
        g_exteriorCellLoader = nullptr;
    }
}

// guess: drops a queued exterior cell by grid coordinates while a thread-local flag is clear.
void ExteriorCellLoader::Function2a25e0(std::int16_t a_x, std::int16_t a_y)
{
    if (!g_cancellingCellLoads_tls_0x5e8) {
        BSWriteLockGuard guard(lock);
        const std::uint32_t key = (static_cast<std::int32_t>(a_x) << 16) | static_cast<std::uint16_t>(a_y);
        queuedCells.Remove(key);
    }
}

// The same, keyed by form ID.
void ExteriorCellLoader::Function2a2680(std::uint32_t a_formID)
{
    if (!g_cancellingCellLoads_tls_0x5e8) {
        BSWriteLockGuard guard(lock);
        queuedCells.Remove(a_formID);
    }
}

std::uint32_t ExteriorCellLoader::QueuedCellCount() const
{
    return queuedCells.table.uiSize - queuedCells.table.uiFree;
}

void ExteriorCellLoader::FinishLoadingAllQueuedCells()
{
    while (QueuedCellCount() != 0) {
        g_ioManager->Flush(false);
    }
}

// Finds or creates the cell of a load request, then loads its land and water data.
void ExteriorCellLoader::LoadCellData(EXTERIOR_CELL_DATA& a_data)
{
    if (a_data.hasCell) {
        a_data.cell->Function2c52d0();
    } else if (!a_data.cell) {
        a_data.cell = a_data.world->Function30d0e0(a_data.x, a_data.y);
    }
    if (!a_data.cell) {
        a_data.cell = dataHandler->NewCell(nullptr, a_data.x, a_data.y, a_data.world);
    }
    if (a_data.cell) {
        a_data.cell->Function2bd4b0();
        if (!a_data.hasCell) {
            TESObjectLAND* land = a_data.cell->Function2bcbf0();
            if (land) {
                land->Function2ad4b0(true, true);
                land->Function2ac260(g_tes->unk12C, nullptr);
            }
            if (!a_data.cell->autoWaterLoaded) {
                float minHeight;
                a_data.cell->Function2bcbf0()->Function2b0850(&minHeight);
                a_data.cell->SetHasWater(a_data.cell->Function2bee00() > minHeight);
                if (g_autoWaterEnabled && FlagWord::IsBitSet(a_data.cell->cellFlags.rawFlags, 1) && !a_data.cell->autoWaterLoaded) {
                    g_autoWaterManager->Function5210d0(a_data.cell, true);
                }
                a_data.cell->autoWaterLoaded = true;
            }
        }
    }
}

void ExteriorCellLoader::AttachLoadedCell(TESObjectCELL* a_cell)
{
    if (a_cell && a_cell->GetCell3D()) {
        g_tes->Function1ab460(a_cell);
    }
}
