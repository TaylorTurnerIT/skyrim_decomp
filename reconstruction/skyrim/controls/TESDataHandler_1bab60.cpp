// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from binary analysis.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: none
// 0x1bab60 TESDataHandler::NewCell
// CI hash: 0x1bab60 ?NewCell@TESDataHandler@@QEAAPEAVTESObjectCELL@@PEBDHHPEAVTESWorldSpace@@@Z
#include "TESDataHandler_1bab60.h"
#include "bscore/AutoMemContext.h"

TESObjectCELL* TESDataHandler::NewCell(const char* a_editorID, std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_world)
{
    if (!a_world) {
        return nullptr;
    }
    AutoMemContext memContext(0x6A);
    TESObjectCELL* cell = new TESObjectCELL();
    if (a_editorID) {
        cell->SetFormEditorID(a_editorID);
    }
    cell->Function2bf550(false);
    cell->cellFlags |= 2;
    cell->Function2bbc80();
    cell->SetCellCoordinates(a_x, a_y);
    if (!a_world->Function30ea60(cell)) {
        delete cell;
        cell = nullptr;
    } else {
        cell->InitItemImpl();
    }
    return cell;
}
