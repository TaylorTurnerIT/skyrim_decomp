// Source exposure: mixed (community headers, symbol tables and the pinned image listing).
// Code origin: original declarations; a second view of the class in ExteriorCellLoader.h with the table members its functions use.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// SPDX-License-Identifier: GPL-3.0-or-later (powerof3/CommonLibSSE declarations; full text: licenses/CommonLibSSE-GPL-3.0.txt)
// TESObjectCELL, TESWorldSpace, TESDataHandler, TES, TESObjectLAND, IOManager, formID, cellFlags, autoWaterLoaded: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectCELL::GetCell3D: CRASHLOGGER_PDB(59818@2026.10.24)
// ExteriorCellLoader: CRASHLOGGER_PDB(59818@2026.10.24) STANDIN
// TESDataHandler::NewCell, ExteriorCellLoader::Release, ExteriorCellLoader::ClearData, ExteriorCellLoader::QueuedCellCount, ExteriorCellLoader::LoadCellData, ExteriorCellLoader::AttachLoadedCell, EXTERIOR_CELL_DATA: SYMBOLS(tesv-2013-map); identification at these addresses is inferred
// ExteriorCellLoader::FinishLoadingAllQueuedCells: CRASHLOGGER_PDB(59818@2026.10.24)
// ExteriorCellScatterTable, ExteriorCellQueuedMap, queuedCells, Remove, Flush, table, uiSize, uiFree, uiLastFree, pSentinel, pTable, unk00, unk18, unk12C, unknown00, unknown10, unknown42, rawFlags, BGSAutoWater, SetHasWater, g_tes, g_ioManager, g_dataHandler, g_exteriorCellLoader, g_autoWaterEnabled, g_autoWaterManager, g_cancellingCellLoads_tls_0x5e8, world, cell, x, y, state, hasCell: GUESS(low) STANDIN
// ExteriorCellLoader::lock: COMMUNITY(powerof3/CommonLibSSE@654e55f, GPL-3.0)
// Function2a25e0, Function2a2680, Function1ab460, Function30d0e0, Function2c52d0, Function2bd4b0, Function2bcbf0, Function2bee00, Function2ad4b0, Function2ac260, Function2b0850, Function5210d0: GUESS(low)
#pragma once

#include "FlagWord.h"
#include "bscore/BSReadWriteLock.h"
#include <cstddef>
#include <cstdint>

class TESWorldSpace;
class TESObjectCELL;

extern __declspec(thread) bool g_cancellingCellLoads_tls_0x5e8;

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectLAND
{
public:
    void Function2ad4b0(bool a_load3D, bool a_arg2);
    void Function2ac260(std::uint32_t a_arg1, void* a_arg2);
    void Function2b0850(float* a_minHeight);
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectCELL
{
public:
    struct CellFlags
    {
        std::uint16_t rawFlags;
    };

    void* GetCell3D();
    void Function2c52d0();
    void Function2bd4b0();
    TESObjectLAND* Function2bcbf0();
    float Function2bee00();

    void SetHasWater(bool a_set)
    {
        if (a_set) {
            cellFlags.rawFlags |= 2;
        } else {
            cellFlags.rawFlags &= static_cast<std::uint16_t>(~2u);
        }
    }

    std::uint8_t unknown00[0x14];  // 00
    std::uint32_t formID;          // 14
    std::uint8_t unknown18[0x28];  // 18
    CellFlags cellFlags;           // 40
    std::uint8_t unknown42[0x03];  // 42
    bool autoWaterLoaded;          // 45
};
static_assert(offsetof(TESObjectCELL, cellFlags) == 0x40, "TESObjectCELL::cellFlags offset");
static_assert(offsetof(TESObjectCELL, autoWaterLoaded) == 0x45, "TESObjectCELL::autoWaterLoaded offset");

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESWorldSpace
{
public:
    TESObjectCELL* Function30d0e0(std::int32_t a_x, std::int32_t a_y);
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* a_editorID, std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_world);
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TES
{
public:
    void Function1ab460(TESObjectCELL* a_cell);

    std::uint8_t unknown00[0x12C];  // 00
    std::uint32_t unk12C;           // 12C
};
static_assert(offsetof(TES, unk12C) == 0x12C, "TES::unk12C offset");

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class BGSAutoWater
{
public:
    void Function5210d0(TESObjectCELL* a_cell, bool a_flag);
};

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class IOManager
{
public:
    void Flush(bool a_flag);
};

class ExteriorCellScatterTable
{
public:
    ~ExteriorCellScatterTable();

    std::uint32_t unk00;       // 00
    std::uint32_t uiSize;      // 04
    std::uint32_t uiFree;      // 08
    std::uint32_t uiLastFree;  // 0C
    void* pSentinel;           // 10
    std::uint64_t unk18;       // 18
    void* pTable;              // 20
};
static_assert(sizeof(ExteriorCellScatterTable) == 0x28, "ExteriorCellScatterTable size");

class ExteriorCellQueuedMap
{
public:
    bool Remove(const std::uint32_t& a_key);

    std::uint64_t unk00;             // 00
    ExteriorCellScatterTable table;  // 08
};
static_assert(sizeof(ExteriorCellQueuedMap) == 0x30, "ExteriorCellQueuedMap size");

struct EXTERIOR_CELL_DATA
{
    TESWorldSpace* world;     // 00
    TESObjectCELL* cell;      // 08
    std::int32_t x;           // 10
    std::int32_t y;           // 14
    std::uint32_t state;      // 18
    bool hasCell;             // 1C
    std::uint8_t unknown1D[3];  // 1D
};
static_assert(sizeof(EXTERIOR_CELL_DATA) == 0x20, "EXTERIOR_CELL_DATA size");

class ExteriorCellLoader
{
public:
    ~ExteriorCellLoader();

    static void Release();

    void Function2a25e0(std::int16_t a_x, std::int16_t a_y);
    void Function2a2680(std::uint32_t a_formID);
    std::uint32_t QueuedCellCount() const;
    void FinishLoadingAllQueuedCells();
    void LoadCellData(EXTERIOR_CELL_DATA& a_data);
    void AttachLoadedCell(TESObjectCELL* a_cell);
    void ClearData();

    BSReadWriteLock lock;               // 00
    ExteriorCellQueuedMap queuedCells;  // 08
};
static_assert(sizeof(ExteriorCellLoader) == 0x38, "ExteriorCellLoader size");

extern TES* g_tes;
extern IOManager* g_ioManager;
extern ExteriorCellLoader* g_exteriorCellLoader;
extern TESDataHandler* g_dataHandler;
extern bool g_autoWaterEnabled;
extern BGSAutoWater* g_autoWaterManager;
