// Source exposure: mixed (pinned image and public declarations).
// Code origin: original partial layouts for grid slot access and cell state.
// GridCellArray, TESObjectCELL, CellState, kAttached, cells, cellState, land3DAttached: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// ResetCenter, GetCellSlot, IsCellAttached, GridCenter, position: GUESS(low)
// SetCenter, Detach, ClearItem: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectCELL::IsReferenceListLocked: CRASHLOGGER_PDB(59818@2026.10.24)
// TESObjectCELL::Function2bfb10: GUESS(low)
// TESObjectCELL::GetCoordinates: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectCELL::QueueAddCellGrassTask: CRASHLOGGER_PDB(59818@2026.10.24)
// TESObjectCELL::cellFlags, TESObjectCELL::worldSpace: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESObjectCELL::Function2bcbf0, TESObjectCELL::Function2bf910, TESObjectCELL::Function2c18e0, TESObjectCELL::Function2cb270, GridCellArray::Function227aa0, TESObjectLAND, TESWorldSpace: GUESS(low) STANDIN
#pragma once

#include "GridArray_226c60.h"

class TESObjectLAND;
class TESWorldSpace;

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectCELL
{
public:
    enum class CellState : std::uint8_t
    {
        kAttached = 7
    };

    std::uint8_t unknown00[0x40];
    std::uint16_t cellFlags;     // 040
    std::uint8_t unknown42[2];
    CellState cellState;         // 044
    std::uint8_t unknown45[0xE3];
    TESWorldSpace* worldSpace;   // 128

    void Function2bfb10();
    bool IsReferenceListLocked();
    TESObjectLAND* Function2bcbf0();
    void GetCoordinates(std::int32_t& a_x, std::int32_t& a_y) const;
    void QueueAddCellGrassTask();
    void Function2bf910(std::uint32_t a_arg);
    void Function2c18e0(bool a_arg);
    void Function2cb270();
};

struct GridCenter
{
    float x;
    float y;
    float z;
};

class GridCellArray : public GridArray
{
public:
    void ResetCenter();
    TESObjectCELL** GetCellSlot(std::uint32_t x, std::uint32_t y) const;
    bool SetCenter(std::int32_t x, std::int32_t y) override;
    void Function227aa0(TESObjectCELL* a_cell);

    // These operations require coordinates inside the current grid.
    bool IsCellAttached(std::uint32_t x, std::uint32_t y) const;
    void ClearItem(std::uint32_t x, std::uint32_t y) override;

private:
    TESObjectCELL** cells;
    GridCenter position;
    bool land3DAttached;
};

static_assert(sizeof(GridCellArray) == 0x30, "cell grid size");
