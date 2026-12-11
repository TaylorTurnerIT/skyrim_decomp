// Source exposure: mixed (community headers; CrashLogger PDB names; symbol files; the pinned image listing).
// Code origin: original declarations; one declaration of the data handler class and its global pointer for the units that include it.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESDataHandler: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESDataHandler::UnloadCell, TESDataHandler::CreateCellAt, TESDataHandler::IsFormIDCreated: CRASHLOGGER_PDB(59818@2026.10.24)
// TESDataHandler::NewCell: SYMBOLS(tesv-2013-map); identification at this address is inferred
// TESDataHandler::Function1c2280, dataHandler: GUESS(low)
#pragma once

#include <cstdint>

class TESObjectCELL;
class TESWorldSpace;

// Partial stand-in, open R1 work: only the member functions that the including units call.
class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* a_cell);
    TESObjectCELL* CreateCellAt(std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_worldSpace, bool a_create);
    TESObjectCELL* NewCell(const char* a_editorID, std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_world);
    bool Function1c2280();
    bool IsFormIDCreated(std::uint32_t a_formID);
};

extern TESDataHandler* dataHandler;
