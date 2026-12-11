// Source exposure: mixed (binary-analysis of the pinned image, community-headers).
// Code origin: original reconstruction from binary analysis; declarations from CommonLibSSE-NG (MIT) and CrashLogger PDB.
// Names from the 2013 map and the Fallout 4 database are permitted by the 2026-11-22 decision in docs/authorizations.md.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// TESDataHandler, TESObjectCELL, TESWorldSpace, cellFlags, SetFormEditorID, InitItemImpl: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT)
// TESDataHandler::NewCell, TESWorldSpace::CellAtCoordinates: SYMBOLS(tesv-2013-map); identification at these addresses is inferred
// SetCellCoordinates, Function2bf550, Function2bbc80, Function30ea60, unk008, unk042: GUESS(low)
#pragma once

#include "bscore/MemoryManager.h"
#include <cstddef>
#include <cstdint>

// 51 virtual slots precede SetFormEditorID.
// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESObjectCELL {
public:
    static void* operator new(std::size_t a_size)
    {
        return MemoryManager::Instance().Allocate(a_size, 0, false);
    }

    virtual ~TESObjectCELL();
    virtual void U01(); virtual void U02(); virtual void U03(); virtual void U04(); virtual void U05(); virtual void U06(); virtual void U07(); virtual void U08();
    virtual void U09(); virtual void U0A(); virtual void U0B(); virtual void U0C(); virtual void U0D(); virtual void U0E(); virtual void U0F(); virtual void U10();
    virtual void U11(); virtual void U12();
    virtual void InitItemImpl();  // 13
    virtual void U14(); virtual void U15(); virtual void U16(); virtual void U17(); virtual void U18(); virtual void U19(); virtual void U1A(); virtual void U1B();
    virtual void U1C(); virtual void U1D(); virtual void U1E(); virtual void U1F(); virtual void U20(); virtual void U21(); virtual void U22(); virtual void U23();
    virtual void U24(); virtual void U25(); virtual void U26(); virtual void U27(); virtual void U28(); virtual void U29(); virtual void U2A(); virtual void U2B();
    virtual void U2C(); virtual void U2D(); virtual void U2E(); virtual void U2F(); virtual void U30(); virtual void U31(); virtual void U32();
    virtual bool SetFormEditorID(const char* a_str);  // 33

    TESObjectCELL();
    void Function2bf550(bool a_set);
    void Function2bbc80();
    void SetCellCoordinates(std::int32_t a_x, std::int32_t a_y);

    std::uint8_t  unk008[0x38];   // 008
    std::uint16_t cellFlags;      // 040
    std::uint8_t  unk042[0x106];  // 042
};
static_assert(offsetof(TESObjectCELL, cellFlags) == 0x40, "cell flags offset");
static_assert(sizeof(TESObjectCELL) == 0x148, "cell size");

// RULE-EXCEPTION: R1, partial view of the class: this unit declares only the members it uses; other units declare other parts. Bases and layout beyond the named members are guesses.
class TESWorldSpace {
public:
    TESObjectCELL* CellAtCoordinates(std::int32_t a_x, std::int32_t a_y);
    bool Function30ea60(TESObjectCELL* a_cell);
};

class TESDataHandler {
public:
    TESObjectCELL* NewCell(const char* a_editorID, std::int32_t a_x, std::int32_t a_y, TESWorldSpace* a_world);
};

