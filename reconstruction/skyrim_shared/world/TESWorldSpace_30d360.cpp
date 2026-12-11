// Source exposure: mixed (the pinned image listing; names and declarations come from the labelled header).
// Code origin: original reconstruction from binary analysis.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/msvc-19.16.27054-o2-reconstruction.json
// Adapted bodies: none
// 0x30d360 TESWorldSpace::Function30d360
// CI hash: 0x30d360 ?Function30d360@TESWorldSpace@@QEAAXPEAVTESObjectCELL@@@Z
// 0x30e3b0 TESWorldSpace::GetLocation
// CI hash: 0x30e3b0 ?GetLocation@TESWorldSpace@@QEAAPEAVBGSLocation@@XZ
#include "TESWorldSpace_30d360.h"
#include "bscore/AutoMemContext.h"

// Removes a cell of this world and deletes it.
void TESWorldSpace::Function30d360(TESObjectCELL* a_cell)
{
    AutoMemContext memContext(0x6A);
    if (!a_cell) {
        return;
    }
    TESWorldSpace* ws = (a_cell->cellFlags & 1) ? nullptr : a_cell->worldSpace;
    if (ws != this) {
        return;
    }
    largeRefData.Function291880();
    TESFile* file = a_cell->GetFile(-1);
    if (file && !file->IsRecordFileLoaded()) {
        return;
    }
    if (!dataHandler->IsFormIDCreated(a_cell->formID)) {
        g_unk3223E18->Function616430(a_cell, 0);
    }
    Function30ebe0(a_cell);
    delete a_cell;
}

BGSLocation* TESWorldSpace::GetLocation()
{
    BGSLocation* result = location;
    if (!result && encounterZone) {
        BGSEncounterZone* zone = encounterZone;
        if (!FlagWord::IsBitSet(formFlags, 3)) {
            std::uint32_t id = encounterZoneID;
            TESForm::AddCompileIndex(id, GetFile(-1));
            zone = static_cast<BGSEncounterZone*>(TESForm::LookupByID(id));
        }
        if (zone && zone != gDefaultEncounterZone) {
            return zone->location;
        }
    }
    return result;
}
